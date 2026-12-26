#pragma once
#include "../../GcLib/gstd/PlayProfile.hpp"

// Both the item and shot renderers submit non-indexed TLX triangle lists.
namespace StgVertexBatch {
	constexpr int stride = sizeof(directx::VERTEX_TLX);
	constexpr int maxVertices = INT_MAX / stride;

	inline int RequiredCapacity(int capacity, int count, int added)
	{
		if(count < 0 || count > capacity || added < 0 || added > maxVertices - count)
			throw gstd::wexception(L"TLX vertex buffer exceeds byte limit");
		if(count + added <= capacity)return capacity;
		int next = capacity == 0 ? 96 : capacity > maxVertices/2 ? maxVertices : capacity*2;
		return (std::max)(next, count + added);
	}

	template<int N>
	inline void AppendVertices(gstd::ByteBuffer& storage, int& count, const directx::VERTEX_TLX (&vertices)[N])
	{
		int capacity = storage.GetSize() / stride;
		int next = RequiredCapacity(capacity, count, N);
		if(next != capacity){
			try{
				storage.SetSize(next * stride);
			}catch(const std::bad_alloc&){
				throw gstd::wexception(L"Cannot grow TLX vertex buffer");
			}
		}
		memcpy(storage.GetPointer(count * stride), vertices, sizeof(vertices));
		count += N;
	}

	inline void Append(gstd::ByteBuffer& storage, int& count, const directx::VERTEX_TLX& vertex)
	{
		const directx::VERTEX_TLX copy[] = {vertex};
		AppendVertices(storage, count, copy);
	}

	inline void AppendQuad(gstd::ByteBuffer& storage, int& count, const directx::VERTEX_TLX* v)
	{
		// Copy before growing storage: v may refer to vertices in this same batch.
		const directx::VERTEX_TLX triangles[] = {v[0], v[2], v[1], v[1], v[2], v[3]};
		AppendVertices(storage, count, triangles);
	}

	template<class Submit>
	inline void ForEachRange(UINT triangles, UINT limit, Submit submit)
	{
		if(!limit)throw gstd::wexception(L"Invalid D3D primitive limit");
		// D3D9 devices advertising 0xffff also limit unique vertices per draw.
		if(limit == 0xffff)limit /= 3;
		for(UINT first = 0; first < triangles; ){
			UINT n = (std::min)(triangles-first, limit);
			submit(first*3, n);
			first += n;
		}
	}

	inline void Draw(IDirect3DDevice9* device, gstd::ByteBuffer& storage, int& count)
	{
		// Keep the caller's texture and FVF changes even for empty batches.
		if(!count)return;
		D3DCAPS9 caps = {};
		if(FAILED(device->GetDeviceCaps(&caps)))throw gstd::wexception(L"Cannot read D3D primitive limit");
		ForEachRange(count/3, caps.MaxPrimitiveCount, [&](UINT first, UINT n){
			if(auto* sample = PlayProfile::current){
				++sample->draws;
				sample->vertices += 3LL*n;
			}
			HRESULT hr = device->DrawPrimitiveUP(D3DPT_TRIANGLELIST, n, storage.GetPointer(first*stride), stride);
			if(FAILED(hr) && hr != D3DERR_DEVICELOST)
				throw gstd::wexception(L"Cannot submit TLX triangle list");
		});
		count = 0;
	}
}
