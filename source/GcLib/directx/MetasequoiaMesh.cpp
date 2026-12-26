#include "../gstd/IntegerConversion.hpp"
#include"MetasequoiaMesh.hpp"
#include"DxUtility.hpp"
#include"DirectGraphics.hpp"

using namespace gstd;
using namespace directx;



/**********************************************************
//MetasequoiaMesh
**********************************************************/

namespace {
	int MqoInteger(Token& token, int minimum, size_t upper)
	{
		int number;
		if(token.GetType() != Token::TK_INT || !TryInt32(token.GetReal(), number) ||
			number < minimum || (number >= 0 && static_cast<size_t>(number) >= upper))
			throw wexception(L"Invalid MQO count or index: " + token.GetElement());
		return number;
	}
}

//MetasequoiaMeshData
MetasequoiaMeshData::MetasequoiaMeshData()
{
}
MetasequoiaMeshData::~MetasequoiaMeshData()
{
}
bool MetasequoiaMeshData::CreateFromFileReader(gstd::ref_count_ptr<gstd::FileReader> reader)
{
	bool res = false;
	if(reader == NULL)return false;
	path_ = reader->GetOriginalPath();
	std::string text;
	int size = reader->GetFileSize();
	if(size <= 0)return false;
	text.resize(size);
	if(reader->Read(&text[0], static_cast<DWORD>(size)) != size)return false;

	gstd::Scanner scanner(text);
	try
	{
		while(scanner.HasNext())
		{
			gstd::Token& tok = scanner.Next();
			if(tok.GetElement() == L"Material")
			{
				_ReadMaterial(scanner);
			}
			else if(tok.GetElement() == L"Object")
			{
				_ReadObject(scanner);
			}
		}

		res = true;
	}
	catch(gstd::wexception& e)
	{
		Logger::WriteTop(StringUtility::Format(L"MetasequoiaMeshData読み込み失敗 %s %d", e.what(), scanner.GetCurrentLine()));
		res = false;
	}	
	return res;
}
void MetasequoiaMeshData::_ReadMaterial(gstd::Scanner& scanner)
{
	const int countMaterial = MqoInteger(scanner.Next(), 0, scanner.GetBufferSize());
	material_.clear();
	scanner.CheckType(scanner.Next(), Token::TK_OPENC);
	scanner.CheckType(scanner.Next(), Token::TK_NEWLINE);

	Material* mat = NULL;
	D3DCOLORVALUE color = {};
	while(true)
	{
		gstd::Token& tok = scanner.Next();
		if(tok.GetType() == Token::TK_CLOSEC)break;
		if(tok.GetType() == Token::TK_NEWLINE)
		{
			mat = NULL;
			continue;
		}
		if(mat == NULL)
		{
			if(material_.size() >= countMaterial || tok.GetType() != Token::TK_STRING)
				throw wexception(L"Invalid MQO material entry");
			material_.push_back(new Material());
			mat = material_.back().GetPointer();
			color = {};
			mat->name_ = tok.GetString();
		}
		else if(tok.GetElement() == L"col")
		{
			scanner.CheckType(scanner.Next(), Token::TK_OPENP);
			color.r = scanner.Next().GetReal();
			color.g = scanner.Next().GetReal();
			color.b = scanner.Next().GetReal();
			color.a = scanner.Next().GetReal();
			scanner.CheckType(scanner.Next(), Token::TK_CLOSEP);
		}
		else if(tok.GetElement() == L"dif" ||
				tok.GetElement() == L"amb" ||
				tok.GetElement() == L"emi" ||
				tok.GetElement() == L"spc")
		{
			D3DCOLORVALUE *value = NULL;
			if(tok.GetElement() == L"dif")value = &mat->mat_.Diffuse;
			else if(tok.GetElement() == L"amb")value = &mat->mat_.Ambient;
			else if(tok.GetElement() == L"emi")value = &mat->mat_.Emissive;
			else if(tok.GetElement() == L"spc")value = &mat->mat_.Specular;

			scanner.CheckType(scanner.Next(), Token::TK_OPENP);
			float num = scanner.Next().GetReal();
			if(value != NULL)
			{
				value->a = color.a;
				value->r = color.r * num;
				value->g = color.g * num;
				value->b = color.b * num;
			}
			scanner.CheckType(scanner.Next(), Token::TK_CLOSEP);
		}
		else if(tok.GetElement() == L"power")
		{
			scanner.CheckType(scanner.Next(), Token::TK_OPENP);
			mat->mat_.Power = scanner.Next().GetReal();
			scanner.CheckType(scanner.Next(), Token::TK_CLOSEP);
		}
		else if(tok.GetElement() == L"tex")
		{
			scanner.CheckType(scanner.Next(), Token::TK_OPENP);
			tok = scanner.Next();

			std::wstring wPathTexture = tok.GetString();
			std::wstring path = PathProperty::GetFileDirectory(path_) + wPathTexture;
			mat->texture_ = new Texture();
			mat->texture_->CreateFromFile(path);
			scanner.CheckType(scanner.Next(), Token::TK_CLOSEP);
		}
	}
	if(material_.size() != countMaterial)throw wexception(L"Missing MQO material");
}
void MetasequoiaMeshData::_ReadObject(gstd::Scanner& scanner)
{
	Object obj;
	bool haveVertices = false, haveFaces = false;
	obj.name_ = scanner.Next().GetString();
	scanner.CheckType(scanner.Next(), Token::TK_OPENC);
	scanner.CheckType(scanner.Next(), Token::TK_NEWLINE);

	std::map<int, std::list<MetasequoiaMeshData::Object::Face*> > mapFace;

	while(true)
	{
		gstd::Token& tok = scanner.Next();
		if(tok.GetType() == Token::TK_CLOSEC)break;
		
		if(tok.GetElement() == L"visible")
		{
			obj.bVisible_ = scanner.Next().GetInteger() == 15;
		}
		else if(tok.GetElement() == L"vertex")
		{
			if(haveVertices || haveFaces)throw wexception(L"Invalid MQO vertex section");
			haveVertices = true;
			const int count = MqoInteger(scanner.Next(), 0, scanner.GetBufferSize());
			scanner.CheckType(scanner.Next(), Token::TK_OPENC);
			scanner.CheckType(scanner.Next(), Token::TK_NEWLINE);
			for(int iVert = 0; iVert < count; iVert++)
			{
				obj.vertices_.emplace_back();
				obj.vertices_[iVert].x = scanner.Next().GetReal();
				obj.vertices_[iVert].y = scanner.Next().GetReal();
				obj.vertices_[iVert].z = -scanner.Next().GetReal();
				scanner.CheckType(scanner.Next(), Token::TK_NEWLINE);
			}
			scanner.CheckType(scanner.Next(), Token::TK_CLOSEC);
			scanner.CheckType(scanner.Next(), Token::TK_NEWLINE);
		}
		else if(tok.GetElement() == L"face")
		{
			if(haveFaces)throw wexception(L"Duplicate MQO face section");
			haveFaces = true;
			const int countFace = MqoInteger(scanner.Next(), 0, scanner.GetBufferSize());
			scanner.CheckType(scanner.Next(), Token::TK_OPENC);
			scanner.CheckType(scanner.Next(), Token::TK_NEWLINE);

			for(int iFace = 0 ; iFace < countFace ; iFace++)
			{
				const int countVert = MqoInteger(scanner.Next(), 2, 5);
				obj.faces_.emplace_back();
				auto* face = &obj.faces_.back();
				face->vertices_.resize(countVert);
				bool hasIndices = false;
				while(true)
				{
					gstd::Token& tok = scanner.Next();
					if(tok.GetType() == Token::TK_NEWLINE)break;
					if(tok.GetElement() == L"V")
					{
						scanner.CheckType(scanner.Next(), Token::TK_OPENP);
						for(int iVert = 0 ; iVert < countVert; iVert++)
							face->vertices_[iVert].indexVertex_ = MqoInteger(scanner.Next(), 0, obj.vertices_.size());
						hasIndices = true;
						scanner.CheckType(scanner.Next(), Token::TK_CLOSEP);
					}
					else if(tok.GetElement() == L"M")
					{
						scanner.CheckType(scanner.Next(), Token::TK_OPENP);
						face->indexMaterial_ = MqoInteger(scanner.Next(), -1, material_.size());
						scanner.CheckType(scanner.Next(), Token::TK_CLOSEP);
					}
					else if(tok.GetElement() == L"UV")
					{
						scanner.CheckType(scanner.Next(), Token::TK_OPENP);
						for(int iVert = 0 ; iVert < countVert; iVert++)
						{
							face->vertices_[iVert].tcoord_.x = scanner.Next().GetReal();
							face->vertices_[iVert].tcoord_.y = scanner.Next().GetReal();
						}
						scanner.CheckType(scanner.Next(), Token::TK_CLOSEP);
					}
				}

				if(!hasIndices)throw wexception(L"Missing MQO face indices");
			}

			scanner.CheckType(scanner.Next(), Token::TK_CLOSEC);
			scanner.CheckType(scanner.Next(), Token::TK_NEWLINE);
		}
		else if(tok.GetType() == Token::TK_ID)
		{
			while(scanner.GetToken().GetType() != Token::TK_OPENC &&
				scanner.GetToken().GetType() != Token::TK_NEWLINE)
			{
				scanner.Next();	
			}
			if(scanner.GetToken().GetType() == Token::TK_OPENC)
			{
				while(scanner.GetToken().GetType() != Token::TK_CLOSEC)
					scanner.Next();
			}
		}
	}

	//不可視ならオブジェクトを作成しない
	if(!obj.bVisible_)return;

	// Take addresses only after the face vector has finished growing.
	// Two-point line segments do not contribute triangles.
	for(auto& face : obj.faces_)
		if(face.vertices_.size() >= 3)mapFace[face.indexMaterial_].push_back(&face);

	//マテリアルごとに仕分けてオブジェクトを作成
	std::map<int, std::list<MetasequoiaMeshData::Object::Face*> >::iterator itrMap;
	for(itrMap = mapFace.begin(); itrMap != mapFace.end(); itrMap++)
	{
		int indexMaterial = itrMap->first;
		std::list<MetasequoiaMeshData::Object::Face*>& listFace = itrMap->second;

		MetasequoiaMeshData::RenderObject* render = new MetasequoiaMeshData::RenderObject();
		obj_.push_back(render);
		if(indexMaterial >= 0)
			render->material_ = material_[indexMaterial];

		int countVert = 0;
		std::list<MetasequoiaMeshData::Object::Face*>::iterator itrFace;
		for(itrFace = listFace.begin(); itrFace != listFace.end(); itrFace++)
		{
			MetasequoiaMeshData::Object::Face* face = *itrFace;
			const int added = face->vertices_.size() == 3 ? 3 : 6;
			if(countVert > INT_MAX / sizeof(VERTEX_NX) - added)throw wexception(L"MQO vertex buffer too large");
			countVert += added;
		}

		std::vector<ref_count_ptr<NormalData> > listNormalData;
		// Normal accumulation is disabled. Avoid allocating an empty record per vertex.
		render->SetVertexCount(countVert);
		int posVert = 0;
		for(itrFace = listFace.begin(); itrFace != listFace.end(); itrFace++)
		{
			MetasequoiaMeshData::Object::Face* face = *itrFace;
			if(face->vertices_.size() == 3)
			{
				int indexVert[3] = 
				{
					face->vertices_[0].indexVertex_,
					face->vertices_[1].indexVertex_,
					face->vertices_[2].indexVertex_,
				};
				D3DXVECTOR3 normal = DxMath::Normalize(
					DxMath::CrossProduct(
						obj.vertices_[indexVert[1]] - obj.vertices_[indexVert[0]],
						obj.vertices_[indexVert[2]] - obj.vertices_[indexVert[0]]
					)
				);

				for(int iVert = 0 ; iVert < 3 ; iVert++)
				{
					int mqoVertexIndex = indexVert[iVert];
					int nxVertexIndex = posVert + iVert;
					VERTEX_NX* vert = render->GetVertex(nxVertexIndex);
					vert->position = obj.vertices_[mqoVertexIndex];
					vert->texcoord = face->vertices_[iVert].tcoord_;
					vert->normal = normal;
/*
					ref_count_ptr<NormalData> norlamData = listNormalData[mqoVertexIndex];
					if(norlamData == NULL)
					{
						norlamData = new NormalData();
						norlamData->normal_ = normal;
						listNormalData[mqoVertexIndex] = norlamData;
					}
					else
					{
						D3DXVECTOR3 tNormal = norlamData->normal_;
						int norlamCountOld = norlamData->listIndex_.size();
						int normalCountNew = norlamCountOld + 1;
						norlamData->normal_.x = tNormal.x * norlamCountOld / normalCountNew + normal.x / normalCountNew;
						norlamData->normal_.y = tNormal.y * norlamCountOld / normalCountNew + normal.y / normalCountNew;
						norlamData->normal_.z = tNormal.z * norlamCountOld / normalCountNew + normal.z / normalCountNew;
					}
					norlamData->listIndex_.push_back(nxVertexIndex);
*/
				}
				posVert += 3;
			}
			else if(face->vertices_.size() == 4)
			{
				int indexVert[4] = 
				{
					face->vertices_[0].indexVertex_,
					face->vertices_[1].indexVertex_,
					face->vertices_[2].indexVertex_,
					face->vertices_[3].indexVertex_,
				};
				D3DXVECTOR3 normals[2] = {
					DxMath::Normalize(
						DxMath::CrossProduct(
							obj.vertices_[indexVert[1]] - obj.vertices_[indexVert[0]],
							obj.vertices_[indexVert[2]] - obj.vertices_[indexVert[0]]
						)
					),
					DxMath::Normalize(
						DxMath::CrossProduct(
							obj.vertices_[indexVert[3]] - obj.vertices_[indexVert[2]],
							obj.vertices_[indexVert[0]] - obj.vertices_[indexVert[2]]
						)
					)
				};

				for(int iVert = 0 ; iVert < 6 ; iVert++)
				{
					int nxVertexIndex = posVert + iVert;
					VERTEX_NX* vert = render->GetVertex(nxVertexIndex);

					int indexFace = iVert;
					if(iVert == 3)indexFace = 2;
					else if(iVert == 4)indexFace = 3;
					else if(iVert == 5)indexFace = 0;

					int mqoVertexIndex = indexVert[indexFace];
					vert->position = obj.vertices_[mqoVertexIndex];
					vert->texcoord = face->vertices_[indexFace].tcoord_;
					vert->normal = iVert < 3 ? normals[0] : normals[1];
/*
					ref_count_ptr<NormalData> norlamData = listNormalData[mqoVertexIndex];
					if(norlamData == NULL)
					{
						norlamData = new NormalData();
						norlamData->normal_ = vert->normal;
						listNormalData[mqoVertexIndex] = norlamData;
					}
					else
					{
						D3DXVECTOR3 tNormal = norlamData->normal_;
						int norlamCountOld = norlamData->listIndex_.size();
						int normalCountNew = norlamCountOld + 1;
						norlamData->normal_.x = tNormal.x * norlamCountOld / normalCountNew + vert->normal.x / normalCountNew;
						norlamData->normal_.y = tNormal.y * norlamCountOld / normalCountNew + vert->normal.y / normalCountNew;
						norlamData->normal_.z = tNormal.z * norlamCountOld / normalCountNew + vert->normal.z / normalCountNew;
					}
					norlamData->listIndex_.push_back(nxVertexIndex);
*/
				}

				posVert += 6;
			}
		}

		const size_t countNormalData = listNormalData.size();
		for(size_t iData = 0 ; iData < countNormalData ; iData++)
		{
			ref_count_ptr<NormalData> normalData = listNormalData[iData];
			if(normalData != NULL)
			{
				const size_t countVertexIndex = normalData->listIndex_.size();
				for(size_t iVert = 0 ; iVert < countVertexIndex ; iVert++)
				{
					int nvVertexIndex = normalData->listIndex_[iVert];
					VERTEX_NX* vert = render->GetVertex(nvVertexIndex);
					vert->normal = normalData->normal_;
				}
			}
		}
	}
}


//MetasequoiaMeshData::RenderObject
void MetasequoiaMeshData::RenderObject::Render()
{
	IDirect3DDevice9* device = DirectGraphics::GetBase()->GetDevice();
	MetasequoiaMeshData::Material* material = material_.GetPointer();
	if(material != NULL)
	{
		if(material->texture_ != NULL)
			SetTexture(material->texture_);
		D3DMATERIAL9 tMaterial = ColorAccess::SetColor(material->mat_, color_);
		device->SetMaterial(&tMaterial);
	}

	RenderObjectNX::Render();
}

//MetasequoiaMesh
bool MetasequoiaMesh::CreateFromFileReader(gstd::ref_count_ptr<gstd::FileReader> reader)
{
	bool res = false;
	{
		Lock lock(DxMeshManager::GetBase()->GetLock());
		if(data_ != NULL)Release();

		std::wstring name = reader->GetOriginalPath();

		data_ = _GetFromManager(name);
		if(data_ == NULL)
		{
			if(!reader->Open())throw gstd::wexception(L"ファイルが開けません");
			data_ = new MetasequoiaMeshData();
			data_->SetName(name);
			MetasequoiaMeshData* data = (MetasequoiaMeshData*)data_.GetPointer();
			res = data->CreateFromFileReader(reader);
			if(res)
			{
				Logger::WriteTop(StringUtility::Format(L"メッシュを読み込みました[%s]", name.c_str()));
				_AddManager(name, data_);
			}
			else
			{
				data_ = NULL;
			}
		}
		else
			res = true;
	}
	return res;
}
bool MetasequoiaMesh::CreateFromFileInLoadThread(std::wstring path)
{
	return DxMesh::CreateFromFileInLoadThread(path, MESH_METASEQUOIA);
}
std::wstring MetasequoiaMesh::GetPath()
{
	if(data_ == NULL)return L"";
	return ((MetasequoiaMeshData*)data_.GetPointer())->path_;
}
void MetasequoiaMesh::Render()
{
	if(data_ == NULL)return;
	
	MetasequoiaMeshData* data = (MetasequoiaMeshData*)data_.GetPointer();

	while(!data->bLoad_)
	{
		::Sleep(1);
	}
	if(data->loadFailed_)return;

	for(int iObj = 0 ; iObj<data->obj_.size(); iObj++)
	{
		MetasequoiaMeshData::RenderObject* obj = (MetasequoiaMeshData::RenderObject*)data->obj_[iObj].GetPointer();
		obj->SetShader(shader_);
		obj->SetPosition(position_);
		obj->SetAngle(angle_);
		obj->SetScale(scale_);
		obj->SetColor(color_);
		obj->SetCoordinate2D(bCoordinate2D_);
		obj->Render();
	}
	
}
std::vector<DxTriangle> MetasequoiaMesh::CreateIntersectionTriangles()
{
	std::vector<DxTriangle> res;
	auto* data = static_cast<MetasequoiaMeshData*>(data_.GetPointer());
	if(!data || !data->bLoad_ || data->loadFailed_)return res;
	for(int iObj = 0 ; iObj<data->obj_.size(); iObj++)
	{
		MetasequoiaMeshData::RenderObject* obj = (MetasequoiaMeshData::RenderObject*)data->obj_[iObj].GetPointer();
		int vertexCount = obj->GetVertexCount();
		for(int iVert = 0 ; iVert < vertexCount - 2;)
		{
			VERTEX_NX* nx1 = obj->GetVertex(iVert);
			VERTEX_NX* nx2 = obj->GetVertex(iVert + 1);
			VERTEX_NX* nx3 = obj->GetVertex(iVert + 2);
			DxTriangle triangle(nx1->position, nx2->position, nx3->position);
			res.push_back(triangle);
		
			iVert += 3;
		}
	}

	return res;
}
