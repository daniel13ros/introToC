#ifndef RING_H
#define RING_H

#include <stdexcept>
#include <iterator>
#include <vector>
#include <string>

// Name: Daniel Rosman
// ID: 211765565

//Exceptions
class ring_overflow : public std::overflow_error {
public:
    explicit ring_overflow(const std::string &msg) : std::overflow_error(msg) {
    }
};

class ring_underflow : public std::underflow_error {
public:
    explicit ring_underflow(const std::string &msg) : std::underflow_error(msg) {
    }
};

//declaration of the ring class
template<class T, int N>
class ring;

//declaration of operator<<
template<class T, int N>
std::ostream &operator<<(std::ostream &os, const ring<T, N> &r);

//-----------------------  ring iterator class -----------------------
template<class T, int N>
class ring_it {
private:
    const ring<T, N> &r;
    int index;

public:
    // constructor of ring_it
    ring_it(const ring<T, N> &r, int index);

    // return if the index equals
    bool operator !=(const ring_it<T, N> &other) const;

    // return the object where the iterator points
    T operator *() const;

    // move the iterator to the next object
    ring_it<T, N> &operator ++();
};

//-----------------------  ring class -----------------------
template<class T, int N>
class ring {
private:
    std::vector<T> ringVector; // Changed from arr to ringVector
    int head; // index head of the queue
    int tail; // index tail of the queue
    int size; // size of the queue

public:
    // constructor ring
    ring();

    // push object to the tail of the ring
    void push_back(const T &value);

    // return the first object of the ring
    T pop_front();

    // return if the ring is empty
    bool isEmpty() const;

    // return if the ring is full
    bool isFull() const;

    // return how many objects have in a ring
    int getSize() const;

    // return iterator pointer of the head of ring
    ring_it<T, N> begin();

    // return iterator pointer of the tail of ring
    ring_it<T, N> end();

    friend class ring_it<T, N>;

    friend std::ostream &operator<<<>(std::ostream &os, const ring<T, N> &r);
};

//-----------------------  Ring implement -----------------------

// constructor ring
template<class T, int N>
ring<T, N>::ring() : ringVector(N), head(0), tail(0), size(0) {}

// push object to the tail of the ring
template<class T, int N>
void ring<T, N>::push_back(const T &value) {
    if (isFull()) {
        throw ring_overflow("Overflow");
    }
    ringVector[tail] = value;
    tail = (tail + 1) % N;
    ++size;
}

// return the first object of the ring
template<class T, int N>
T ring<T, N>::pop_front() {
    if (size==0) {
        throw ring_underflow("Underflow");
    }
    T value = ringVector[head];
    head = (head + 1) % N;
    --size;
    return value;
}

// return if the ring is empty
template<class T, int N>
bool ring<T, N>::isEmpty() const {
    return size == 0;
}

// return if the ring is full
template<class T, int N>
bool ring<T, N>::isFull() const {
    return size == N;
}

// return how many objects have in a ring
template<class T, int N>
int ring<T, N>::getSize() const {
    return size;
}

// return iterator pointer of the head of ring
template<class T, int N>
ring_it<T, N> ring<T, N>::begin() {
    return ring_it<T, N>(*this, head);
}

// return iterator pointer of the tail of ring
template<class T, int N>
ring_it<T, N> ring<T, N>::end() {
    return ring_it<T, N>(*this, tail);
}

//----------------------- ring it implementation-----------------------


// constructor of ring_it
template<class T, int N>
ring_it<T, N>::ring_it(const ring<T, N> &r, int index) : r(r), index(index) {
}

// return if the index equals
template<class T, int N>
bool ring_it<T, N>::operator !=(const ring_it<T, N> &other) const {
    return index != other.index;
}

// return the object where the iterator points
template<class T, int N>
T ring_it<T, N>::operator *() const {
    return r.ringVector[index];
}

// move the iterator to the next object
template<class T, int N>
ring_it<T, N> &ring_it<T, N>::operator ++() {
    index = (index + 1) % N;
    return *this;
}

//Print the elements
template <class T, int N>
std::ostream &operator<<(std::ostream &os, const ring<T, N> &r) {
    if (r.isEmpty()) {
        return os;
    }
    std::string std1("[ ");
    std::string std2("]");
    if (r.isFull()) {
        os << std1 << r.ringVector[r.head] << " ";
        for (int i = (r.head + 1) % N; i != r.tail; i = (i + 1) % N) {
            os << r.ringVector[i] << " ";
        }
        os << std2;
    } else {
        os << std1;
        for (int i = r.head; i != r.tail; i = (i + 1) % N) {
            os << r.ringVector[i] << " ";
        }
        os << std2;
    }
    return os;
}

#endif