// Repository.h - шаблон класса: хранилище объектов любого типа T в оперативной памяти (STL vector).
#pragma once
#include <algorithm>
#include <memory>
#include <vector>

namespace salon {

template <typename T>
class Repository {
public:
    using Ptr = std::shared_ptr<T>;   // умный указатель

    void add(Ptr item) { items_.push_back(std::move(item)); }
    void setAll(std::vector<Ptr> items) { items_ = std::move(items); }
    const std::vector<Ptr>& all() const { return items_; }
    std::size_t size() const { return items_.size(); }

    // Шаблонные методы: условие поиска передаётся лямбда-выражением
    template <typename Pred>
    Ptr findIf(Pred predicate) const {
        for (const Ptr& item : items_) {
            if (predicate(*item)) return item;
        }
        return nullptr;
    }

    template <typename Pred>
    std::vector<Ptr> filter(Pred predicate) const {
        std::vector<Ptr> result;
        for (const Ptr& item : items_) {
            if (predicate(*item)) result.push_back(item);
        }
        return result;
    }

    template <typename Pred>
    bool removeIf(Pred predicate) {
        auto newEnd = std::remove_if(items_.begin(), items_.end(),
                                     [&](const Ptr& item) { return predicate(*item); });
        bool removed = newEnd != items_.end();
        items_.erase(newEnd, items_.end());
        return removed;
    }

private:
    std::vector<Ptr> items_;
};

} // namespace salon
