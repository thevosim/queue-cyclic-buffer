#ifndef QUEUE_CYCLIC_BUFFER_H
#define QUEUE_CYCLIC_BUFFER_H
#include <cstddef>


template<class T, class TContainer>
class Queue
{
	TContainer data;
    size_t head_ = 0;
    size_t tail_ = 0;
    size_t size_ = 0;
public:
    Queue() : data{} {}
    Queue(TContainer data1)
    :
    data{data1},
    size_{data1.size()}
    {}
    Queue(int n, T el)
    : 
    data{n, el} ,
    size_{n}
    {}
    Queue(int n) 
    : 
    data{n},
    size_{n},

    {}
	void push(const T& el)
    {
        if(tail_ + 1 != head_) data[tail_] = el;
        else
        {
            TContainer temp(2 * data.size());
            for(int i = head_; i < tail_ + size_; ++i)
            {
                int index = i % size_;
                temp[i - head_] = data[index];
            }
            temp[tail] = el;
        }
        ++tail_;
        ++size_;
    }
	void pop()
    {
        if(head_ != tail_) 
        {
            ++head_;
            --size_;
        }
        else return;
    }
	T front() const
    {
        if(head_ != tail_) return data[head_];
        else throw "The queue is empty and has no front";
    }
	T back() const 
    {
        if(head_ != tail_) return data[tail_];
        else throw "The queue is empty and has no back";
    }
    size_t frontInd() {return head_;}
    size_t backInd() {return tail_;}
	size_t size() const {return size_;}
	void clear() {data.clear();}
	bool empty() const {return head_ == tail_;}
};

#endif