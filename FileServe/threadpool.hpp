/*
    线程池模块 -- 线程池中的线程向生产消费队列中拿取数据 然后对数据进行处理
*/

#ifndef __M_THREADPOOL_H__
#define __M_THREADPOOL_H__
#include<iostream>
#include<pthread.h>
#include<functional>
#include<vector>
#include<unistd.h>
#include"procom.hpp"
#include"data.hpp"
#include"sock.hpp"
#include"util.hpp"

#define NUM 5   //线程数量

//extern Hxy_File::DataManager* _data;

namespace Hxy_File
{
    using func_t = void*(*)(void*);
    //线程数据类
    struct ThreadData
    {
        std::string name;
        void* tp;
    };
    //线程类
    class Thread
    {
        public:
        using ptr = std::shared_ptr<Thread>;
        public:
        Thread(int i,func_t callback,void*argc)
        :_callback(callback)
        {
            std::string name = "thread : "+std::to_string(i);
            _tdata.name = name;
            _tdata.tp = argc;
        }
        void run()
        {
            pthread_create(&_tid,nullptr,_callback,(void*)&_tdata);
        }
        void join()
        {
            pthread_join(_tid,nullptr);
        }
        std::string GetName()
        {
            return _tdata.name;
        }
        ~Thread()
        {
            join();
        }
        private:
        pthread_t _tid; //线程id
        ThreadData _tdata;  //回调函数参数
        func_t _callback;   //回调函数
    };
    class ThreadPool
    {
        private:
        //线程回调函数
        static void* Routine(void* argc)
        {
            //启动线程池后每个线程都会调用这个会回调函数
            //1、将参数转换成线程数据类型
            ThreadData* data = (ThreadData*)argc;
            ThreadPool* task = (ThreadPool*)data->tp;
            while(1)
            {
                int sock;
                //2、每个线程进行向阻塞队列中拿取任务
                task->pop(&sock);   //获取任务成功则会继续往下走，没有则在这个地方阻塞
                //3、在对应sock内进行读取数据
                char buffer[10240];
                int n = recv(sock,buffer,sizeof(buffer) -1 ,0); //读取数据
                if(n < 0) 
                {
                    //读取异常
                    std::cout<<"recv失败\n";
                    std::string s = "FALSE";
                    send(sock,s.c_str(),s.size(),0);
                    close(sock);
                    break;
                }
                else if(n == 0)
                {
                    //对端关闭
                    close(sock);
                    continue;
                }
                else
                {
                    //buffer[n] = 0;
                    std::cout<<"线程："<<data->name<<" 获取一个sock : "<<sock<<std::endl;
                    //4、讲网络传入过来的数据进行拿取
                    std::string body = buffer;
                    //5、拿取成功后讲数据进行反序列化
                    Json::Value val;
                    Hxy_File::JsonUtil::Deserialization(body,&val);
                    //6、反序列化成功组织对应成FileInfo类型
                    Hxy_File::FileInfo info;
                    info.filename = val["filename"].asCString();
                    info.body = val["body"].asCString();
                    info.size = val["size"].asInt();
                    info.mtime = val["mtime"].asInt();
                    //7、将组合好的数据调用对应的业务接口 -- 将文件数据写入到目录中
                    if(task->_data.Insert(info))
                    {
                        std::string s = "OK";
                        send(sock,s.c_str(),s.size(),0);
                        std::cout<<"向对端回应成功\n";
                    }
                    //处理完数据后将套接字放回缓冲区
                    task->push(sock);
                    sleep(2);
                }
            }
            return nullptr;
        }
        ThreadPool(int num = NUM)
        {
            for(int i = 1;i<=num;i++)
            {
                _threads.push_back(std::make_shared<Thread>(i,&Routine,this));
            }
        }
        ThreadPool(const ThreadPool& t) = delete;
        void operator=(const ThreadPool& t) = delete;
        public:
        static ThreadPool* GetInstance(int num = NUM)
        {
            //单例模式
            static ThreadPool* tp = new ThreadPool(num);
            return tp;
        }
        void start() //启动线程池
        {
            for(auto t : _threads)
            {
                t->run();
            }
        }
        void push(int sock) //放任务
        {
            _bq.PushTask(sock);//内部已经实现线程安全 则不需要加锁
        }
        void pop(int* sock)  //拿出任务
        {
            _bq.PopTack(sock);
        }
        ~ThreadPool()
        {
            //使用了智能指针 不需要是否对象
            //线程使用了RAII模式也不需要
        }
        private:
            std::vector<Thread::ptr> _threads;  //线程数组
            Hxy_File::BlockingQueue<int> _bq; //阻塞队列  
            DataManager _data;  
    };
}


#endif