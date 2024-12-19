/*
    生产消费者任务队列
*/

#ifndef __M_PROCOM_H__
#define __M_PROCOM_H__
#include <iostream>
#include <queue>
#include <mutex>

#define N 100 // 当前队列能存放最大的任务数
namespace Hxy_File
{
    
template<class T>
class BlockingQueue
{
private:
    void _ProductWait() // 当队列为满的时候，生产者进行等待
    {
        pthread_cond_wait(&_empty, &_mutex);
    }
    void _ConsumerWait() // 当队列为空的时候，消费者进行等待
    {
        //pthread_cond_wait(&_full, &_mutex_c);
        pthread_cond_wait(&_full, &_mutex);
    }
    void _ProductSignal() // 唤醒生产者等待
    {
        pthread_cond_signal(&_empty);
    }
    void _ComsumerSignal() // 唤醒消费者等待
    {
        pthread_cond_signal(&_full);
    }
    bool _IsEmpty() // 判断队列是否为空
    {
        return 0 == _bq.size();
    }
    bool _IsFull() // 判断队列是否为满
    {
        return _capacity == _bq.size();
    }

public:
    BlockingQueue() // 构造函数
        : _capacity(N)
    {
        // 初始化互斥量 和 条件变量
        pthread_mutex_init(&_mutex,nullptr);
        pthread_cond_init(&_full, nullptr);
        pthread_cond_init(&_empty, nullptr);
    }
    void PushTask(T s) // 生产任务
    {
        // push到队列的时候需要拿到锁
        //std::unique_lock< pthread_mutex_t> mtx(_mutex);
        pthread_mutex_lock(&_mutex);
        while (_IsFull()) // 拿到锁后对队列进行判断是否为满，能否放入数据，如果为满唤醒消费者，生产线程进行阻塞
        {
            // 当队列为满后，唤醒消费者线程，进行拿去数据
            _ComsumerSignal();
            std::cout << "队列为满，等待消费者拿取任务" << std::endl;
            //阻塞等待队列
            _ProductWait();
        }
        //队列不为满，线程可进行推送任务
        _bq.push(s);
        _ComsumerSignal();  //推送任务完成后唤醒消费者拿任务
        pthread_mutex_unlock(&_mutex);
    }

    void PopTack(T* t) // 拿取任务
    {
        //std::unique_lock<pthread_mutex_t> mtx(_mutex);
        pthread_mutex_lock(&_mutex);
        //消费者拿取任务
        while(_IsEmpty())  //在拿取任务前，判断队列是否为空，如果为空唤醒生产者，消费者线程进行阻塞
        {
            _ProductSignal();
            std::cout<<"队列为空，消费者等待生产者生产"<<std::endl;
            _ConsumerWait();
        }
        *t = _bq.front(); _bq.pop(); //拿取数据
        _ProductSignal();
        pthread_mutex_unlock(&_mutex);
    }
    ~BlockingQueue() // 析构函数
    {
    }

private:
    std::queue<T> _bq;    // 阻塞队列--任务队列
    int _capacity;          // 队列存入任务的数量
    pthread_mutex_t _mutex;  // 互斥量 -- 互斥锁
    pthread_cond_t _full;   // 条件变量 -- 队列为满的情况
    pthread_cond_t _empty;  // 条件变量 -- 队列为空的情况
};

}
#endif