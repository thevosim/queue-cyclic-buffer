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
    Queue(){}
    Queue(TContainer data1)
    :
    data(data1),
    size_{data1.size()}
    {}
    Queue(size_t n, T el)
    : 
    data(n, el),
    size_{n},
    tail_{n - 1}
    {}
    Queue(size_t n) 
    : 
    data(n)
    {}
	void push(const T& el)
    {
        if(data.empty()) 
        {
            data.resize(1);
            data[tail_] = el;
            ++size_;
            ++tail_;
            return;
        }
        if(((tail_ + 1) % data.size()) != head_) 
        {
            data[tail_] = el;
            ++tail_;
            tail_ %= data.size();
            ++size_;
        }
        else
        {
            TContainer temp(2 * data.size() + 2);
            tail_ = size_;
            for(int i = head_; i < size_ + head_; ++i)
            {
                int index = i % data.size();
                temp[i - head_] = data[index];
            }
            temp[tail_] = el;
            head_ = 0;
            data = temp;
            ++size_;
            ++tail_;
        }
    }
	void pop()
    {
        if(head_ != tail_) 
        {
            ++head_;
            head_ %= data.size();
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
        if(head_ != tail_) return data[backInd()];
        else throw "The queue is empty and has no back";
    }
    size_t frontInd() const {return head_;}
    size_t backInd() const {return (tail_ + data.size() - 1) % data.size();}
	size_t size() const {return size_;}
	void clear() 
    {
        data.clear();
        head_ = 0;
        tail_ = 0;
        size_ = 0;
    }
	bool empty() const {return head_ == tail_;}
};

#endif