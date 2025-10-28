#pragma once
#include "blocks/block.hpp"
#include <vector>
#include <memory>

template <typename T>
class ReorderedVectorView {
private:
    std::vector<std::unique_ptr<T>> &data_;
    std::vector<int> &order_;
public:
    ReorderedVectorView(std::vector<std::unique_ptr<T>> &data, std::vector<int> &order)
        : data_(data), order_(order) {};
    
    class Iterator {
    private:
        std::vector<std::unique_ptr<T>> &data_;  
        std::vector<int>::iterator order_iter_ ;     
    protected:
        const std::vector<int>::iterator& order_iter() const { return order_iter_; };
    public:
        Iterator(std::vector<std::unique_ptr<T>> &data, std::vector<int>::iterator order_iter) 
            : data_(data), order_iter_(order_iter) {}

        T& operator*() const {
            return *data_[*order_iter_];
        }

        Iterator& operator++() { // Prefix increment
            ++order_iter_;
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return this->order_iter_ != other.order_iter();
        }
    };

    Iterator begin() {
        return Iterator(data_, order_.begin());
    };

    Iterator end() {
        return Iterator(data_, order_.end());
    };
};

class Model {
private:
    std::vector<std::unique_ptr<Block>> &blocks_;
    std::vector<int> &compute_order_;
public:
    Model(std::vector<std::unique_ptr<Block>> &blocks, std::vector<int> &compute_order)
        : blocks_(blocks), compute_order_(compute_order) {};
    
    ReorderedVectorView<Block> orderedBlocks() {
        return ReorderedVectorView<Block>(blocks_, compute_order_);
    };
};
