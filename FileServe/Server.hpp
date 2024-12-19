/*
    Tcp服务器模块
*/

#ifndef __M_TCPSERVER_H__
#define __M_TCPSERVER_H__
#include"threadpool.hpp"

namespace Hxy_File
{
    class TcpServer
    {
        TcpServer(const std::string& ip,const int16_t& port)
        :_ip(ip),_port(port)
        {
            _tp = Hxy_File::ThreadPool::GetInstance(6);  //初始化线程池
            Socket sock;
            _listensock = _sock.Getsocket();   //创建套接字
            _sock.Bind(_listensock,ip,port);   //绑定ip和端口号
            _sock.Listen(_listensock); //对套接字进行监听
        }
        public:
        static TcpServer* GetInstance(const std::string& ip = "0.0.0.0",const int16_t& port = 8888)
        {
            static TcpServer* tsv= new TcpServer(ip,port);
            return tsv;
        }
        void RunThreadPool()
        {
            _tp->start();
        }
        //启动服务器
        void start()
        {
            while(1)
            {
                //对listensock进行获取请求
                std::string ip;
                uint16_t port;
                int sock = _sock.Accept(_listensock,&ip,&port);
                if(sock < 0)
                {
                    std::cout<<"accept 获取连接失败\n";
                    exit(-1);
                }
                std::cout<<"获取一个新的连接 sock :"<<sock<<std::endl;;
                //获取新的请求的sock放入线程池当中
                _tp->push(sock);
            }
        }
        ~TcpServer()
        {
            if(_listensock >= 0)
                close(_listensock);
        }
        private:
        std::string _ip;
        int16_t _port;
        ThreadPool* _tp;
        int _listensock;
        Socket _sock;
    };
}

#endif