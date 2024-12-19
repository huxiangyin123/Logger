#include<queue>
#include<unistd.h>
#include<unordered_set>
#include"sock.hpp"
#include"util.hpp"
#include"data.hpp"


#define UPLOAD_PATH "./upload/"
/*
    客户端处理的逻辑：
        启动客户端，客户端将UPLOAD_PATH目录下的文件读取
        读取的数据将文件路径保存在一个队列中，然后通过这个队列向服务器
        发送对应的数据，发送成功的文件服务器需要给客户端线程返回ok，否则返回false
        返回正确的文件则在当前目录中删除，失败则插入到队列尾部再一次发送
*/

static std::string ip = "139.9.209.130";
static int16_t port = 8888;
std::queue<std::string> q;  //取数据和插入数据需要加锁
std::mutex mtx;
std::unordered_set<std::string> hash;

int main(int argc,char* argv[])
{
    //1.启动服务器，先创建UPLOAD_PATH目录
    if(!Hxy_File::FileUtil(UPLOAD_PATH).Exists()) //文件存在则不创建
    {
        Hxy_File::FileUtil(UPLOAD_PATH).CreateDirectory();
    }

    //创建套接字
    Hxy_File::Socket s;
    int clientsock = s.Getsocket();

    if(!s.Connect(clientsock,ip,port))
    {
        std::cout<<"连接失败\n";
        return -1;
    }

    //2.将目录数据读取到队列当中
    while(1)
    {
        std::vector<std::string> paths;
        Hxy_File::FileUtil fu(UPLOAD_PATH);
        if(fu.GetDirectorys(&paths) == false)
            break;
        for(auto path : paths)
        {
            if(!hash.count(path))   //不存在才插入到队列
            {
                std::unique_lock<std::mutex> mutex(mtx);
                q.push(path);
                hash.insert(path);
            }
        }

        //对队列中的数据进行组织
        while(q.size())
        {
            std::string path = q.front();
            std::cout<<"front : "<<path<<std::endl;
            // -- todo
            Hxy_File::FileUtil fu(path);
            std::string filename = fu.FileName();
            int mtime = fu.LastMTime();
            std::string body;
            if(fu.GetContent(&body) == false)
            {
                std::cout<<"读取文件失败\n";
                exit(-1);
            }
            int size = fu.FileSize();
            
            Json::Value val;
            val["filename"] = filename;
            val["body"] = body;
            val["size"] = size;
            val["mtime"] = mtime;
            //序列化
            std::string content;
            Hxy_File::JsonUtil::Serializable(val,&content);

            //发送数据给服务器
            ssize_t n = send(clientsock,content.c_str(),content.size(),0);
            if(n < 0)
            {
                std::cout<<"发送失败\n";
                close(clientsock);  
                return -1;
            }
            else if(n==0)
            {
                std::cout<<"链接关闭\n";
                close(clientsock);
                return 0;
            }
            else{
                std::cout<<"发送成功\n";
                char buffer[64];
                ssize_t n = recv(clientsock,buffer,sizeof buffer -1,0);
                if(n < 0) 
                {
                    //读取异常
                    std::cout<<"recv失败\n";
                    close(clientsock);
                    exit(-1);
                }
                else if(n > 0)
                {
                    std::string res = buffer;
                    std::cout<<"res : "<<res<<std::endl;
                    if(res == "OK")
                    {
                        fu.RemoveFile();
                        q.pop();
                        hash.erase(path);
                    std::cout<<"queue size : "<<q.size()<<std::endl;
                    }
                    else{
                        q.pop();
                        q.push(path);
                    std::cout<<"queue size : "<<q.size()<<std::endl;
                    }
                }
            }
            sleep(5);
        }
    }
    //3.使用线程进行发送 -- 写一个线程处理函数
    //4.创建套接字，连接服务器
    close(clientsock);
    return 0;
}