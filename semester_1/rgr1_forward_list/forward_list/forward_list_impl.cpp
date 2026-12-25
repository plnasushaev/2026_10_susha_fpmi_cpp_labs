#include "forward_list_impl.h"
#include <utility>

// итераторы

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head_->next_);
}  // на первый реальный элемент

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_->next_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head_->next_);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(head_);
}  // на фиктивный узел

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(head_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(head_);
}

//констр, дестр, присваивание

ForwardList::ForwardList() : size_(0), head_(new Node(0))  {
}

ForwardList::ForwardList(const ForwardList& other) : ForwardList() {
    Node* current_this = head_;
    Node* current_other = other.head_->next_;
    while (current_other != nullptr) {
        current_this->next_ = new Node(current_other->value_);
        current_this = current_this->next_;
        current_other = current_other->next_;
    }
    size_ = other.size_;
}

ForwardList::ForwardList(size_t count, int32_t value) : ForwardList() {
    for (size_t i = 0; i < count; ++i) {
        PushFront(value);
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> initlist) : ForwardList() {
    Node* current = head_;
    for (int32_t value : initlist) {
        current->next_ = new Node(value);
        current = current->next_;
        ++size_;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        ForwardList temp(other);
        std::swap(head_, temp.head_);
        std::swap(size_, temp.size_);
    }
    return *this;
}

ForwardList::~ForwardList() {
    Clear();
    delete head_;
}

//работа с элементами

void ForwardList::PushFront(int32_t value) {
    Node* new_node = new Node(value);
    new_node->next_ = head_->next_;
    head_->next_ = new_node;
    ++size_;
}

void ForwardList::PopFront() {
    if (head_->next_ == nullptr) {
        return;
    }
    Node* temp = head_->next_;
    head_->next_ = temp->next_;
    delete temp;
    --size_;
}

void ForwardList::Remove(int32_t value) {
    Node* previos = head_;
    while (previos->next_ != nullptr) {
        if (previos->next_->value_ == value) {
            Node* temp = previos->next_;
            previos->next_ = temp->next_;
            delete temp;
            --size_;
        } else {
            previos = previos->next_;
        }
    }
}

void ForwardList::Clear() {
    while (head_->next_ != nullptr) {
        PopFront();
    }
}

bool ForwardList::FindByValue(int32_t value) {
    Node* current = head_->next_;
    while (current != nullptr) {
        if (current->value_ == value) {
            return true;
        }
        current = current->next_;
    }
    return false;
}

//вывод/возврат

void ForwardList::Print(std::ostream& out) {
    Node* current = head_->next_;
    while (current != nullptr) {
        out << current->value_;
        if (current->next_ != nullptr) {
            out << ' ';
        }
        current = current->next_;
    }
}

int32_t ForwardList::Front() const {
    return head_->next_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}

//SpliceAfter

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.size_ == 0) {
        return;
    }

    Node* other_last = other.head_;
    while (other_last->next_ != nullptr) {
        other_last = other_last->next_;
    }

    Node* pos_node = pos.position_;
    other_last->next_ = pos_node->next_;
    pos_node->next_ = other.head_->next_;

    other.head_->next_ = nullptr;
    size_ += other.size_;
    other.size_ = 0;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* pos_node = pos.position_;
    Node* it_node = it.position_;

    if (pos_node == it_node || pos_node == it_node->next_ || it_node->next_ == nullptr) {
        return;
    }

    Node* target = it_node->next_;
    it_node->next_ = target->next_;

    target->next_ = pos_node->next_;
    pos_node->next_ = target;

    if (this != &other) {
        ++size_;
        --other.size_;
    }
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first,
                              ConstIterator last) {
    Node* pos_node = pos.position_;
    Node* first_node = first.position_;
    Node* last_node = last.position_;

    if (first_node == last_node || first_node->next_ == last_node || pos_node == first_node) {
        return;
    }

    Node* range_last = first_node;
    size_t moved_count = 0;
    while (range_last->next_ != last_node) {
        range_last = range_last->next_;
        ++moved_count;
    }

    Node* range_first = first_node->next_;

    first_node->next_ = last_node;

    range_last->next_ = pos_node->next_;
    pos_node->next_ = range_first;

    if (this != &other) {
        size_ += moved_count;
        other.size_ -= moved_count;
    }
}