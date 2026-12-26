#pragma once
#include <cstddef>
#include <map>
#include <vector>

// Shot and item IDs are script-defined. Keep common IDs directly indexed,
// but never allocate slots for a long gap leading to a large ID.
template<class Ptr>
class StgDefinitionTable {
    static constexpr int DenseLimit = 65536;
    std::vector<Ptr> dense_;
    std::map<int, Ptr> sparse_;
public:
    Ptr Get(int id) const {
        if(id < 0)return Ptr();
        if(id < DenseLimit)
            return static_cast<std::size_t>(id) < dense_.size() ? dense_[id] : Ptr();
        auto found = sparse_.find(id);
        return found == sparse_.end() ? Ptr() : found->second;
    }

    void Set(int id, const Ptr& value) {
        if(id < 0)return;
        if(id >= DenseLimit){
            sparse_[id] = value;
            return;
        }
        if(static_cast<std::size_t>(id) >= dense_.size())dense_.resize(id + 1);
        dense_[id] = value;
    }

    // Publish only records supplied by this file, in ascending ID order.
    template<class Prepare>
    void MergeFrom(const StgDefinitionTable& source, Prepare prepare) {
        if(dense_.size() < source.dense_.size())dense_.resize(source.dense_.size());
        for(std::size_t i = 0; i < source.dense_.size(); ++i){
            Ptr value = source.dense_[i];
            if(value == nullptr)continue;
            prepare(value);
            dense_[i] = value;
        }
        for(const auto& pair : source.sparse_){
            Ptr value = pair.second;
            prepare(value);
            sparse_[pair.first] = value;
        }
    }
};
