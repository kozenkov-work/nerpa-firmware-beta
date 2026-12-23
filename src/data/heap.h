#pragma once

#include "data/types/types.h"

#include <cstddef>
#include <utility>

class HeapRef {
public:
    HeapRef() noexcept = default;

    HeapRef(const HeapRef& other) noexcept : object_(other.object_) {
        if (object_) ++object_->refs;
    }

    HeapRef(HeapRef&& other) noexcept
        : object_(std::exchange(other.object_, nullptr)) {}

    HeapRef& operator=(HeapRef other) noexcept {
        std::swap(object_, other.object_);
        return *this;
    }

    ~HeapRef() {
        if (object_ && --object_->refs == 0) delete object_;
    }

    bool sameObject(const HeapRef& other) const noexcept {
        return object_ == other.object_;
    }

    ValueType type() const noexcept {
        return object_ ? object_->type : ValueType::None;
    }

private:
    friend class Value;

    struct Object {
        explicit Object(ValueType type) : type(type) {}
        virtual ~Object() = default;

        const ValueType type;
        std::size_t refs = 1;
    };

    template <class T, ValueType Kind>
    struct BufferObject;

    explicit HeapRef(Object* object) noexcept : object_(object) {}
    explicit HeapRef(Str text);
    struct ArrayObject;
    explicit HeapRef(Array items, ArrayType type);
    ArrayObject& arrayObject() const;

    Str getStr() const;
    Array getArray() const;

    Object* object_ = nullptr;
};
