/*
    套接字类 -- 将soket封装成一个类
*/
#ifndef __M_SOCKET_H__
#define __M_SOCKET_H__
#include<iostream>
#include<string>
#include<cstring>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

namespace Hxy_File
{
    class Socket
    {
        static const int gbacklog = 20;
        public:
        Socket()
        {}

        int Getsocket()
        {
            int listensock = socket(AF_INET,SOCK_STREAM,0);
            if(listensock < 0)
            {
                std::cout<<"套接字创建失败\n";
                exit(-1);
            }
            std::cout<<"套接字创建成功\n";
            return listensock;
        }

        void Bind(int listensock,const std::string& ip = "0.0.0.0",const uint16_t& port = 8888)
        {
            struct sockaddr_in bindaddr;
            memset(&bindaddr,0,sizeof(bindaddr));
            bindaddr.sin_family = AF_INET;
            bindaddr.sin_port = htons(port);
            bindaddr.sin_addr.s_addr = ip.empty() ? INADDR_ANY : inet_addr(ip.c_str());
            int len = sizeof(bindaddr);
            if(bind(listensock,(struct sockaddr*)&bindaddr,len) < 0)
            {
                std::cout<<"套接字绑定失败\n";
                exit(-1);
            }
            std::cout<<"套接字绑定成功\n";
        }

        void Listen(int listensock)
        {
            if(listen(listensock,gbacklog)<0)
            {
                std::cout<<"套接字监听失败\n";
                exit(-1);
            }
            std::cout<<"套接字监听成功\n";
        }
        
        int Accept(int sock,std::string* ip,uint16_t* port)
        {
            struct sockaddr_in addr;
            memset(&addr,0,sizeof addr);
            socklen_t len;
            int acceptsock = accept(sock,(struct sockaddr*)&addr,&len);
            if(acceptsock < 0)
            {
                std::cout<<"向套接字获取数据失败\n";
                exit(-1);
            }
            std::cout<<"向套接字获取数据成功" <<"acceptsock : "<<acceptsock<<std::endl;
            *ip = inet_ntoa(addr.sin_addr);
            *port = ntohs(addr.sin_port);
            return acceptsock;
        }

        bool Connect(int sock,const std::string& ip,const uint16_t& port)
        {
            struct sockaddr_in addr;
            memset(&addr,0,sizeof addr);
            addr.sin_family = AF_INET;
            addr.sin_port = htons(port);
            addr.sin_addr.s_addr = inet_addr(ip.c_str());
            socklen_t len = sizeof addr;
            if(connect(sock,(struct sockaddr*)&addr,len) < 0)
            {
                std::cout<<"sock连接失败。。\n";
                return false;
            }
            std::cout<<"sock 连接成功\n";
            return true;
        }
    };
}
#endif
