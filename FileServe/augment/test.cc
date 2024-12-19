#include<queue>
#include<unistd.h>
#include<unordered_set>
#include<sstream>
#include"../sock.hpp"
#include"../util.hpp"
#include"../data.hpp"
/*
    测试文件
        进行创建多个套接字对服务器进行发送文件
*/
#define UPLOAD_PATH "./upload"
#define N 5

static std::string ip = "139.9.209.130";
static int16_t port = 8888;

struct ThreadData
{
    ThreadData(){}
    ThreadData(std::string n,int s,std::string p)
    :name(n),sock(s),path(p)
    {}
    ~ThreadData(){}
    std::string name;
    int sock;
    std::string path;
};

void* Rountine(void* argc)
{
    ThreadData* data = (ThreadData*)argc;
    std::queue<std::string> q; 
    std::unordered_set<std::string> hash;
    std::string name = data->name;
    int clientsock = data->sock;
    std::string path = data->path;
    std::cout<<"创建线程成功 ： "<<name<<" "<<clientsock<<" "<<path<<std::endl;
    //2.将目录数据读取到队列当中
    while(1)
    {
        std::vector<std::string> paths;
        Hxy_File::FileUtil fu(path);
        if(fu.GetDirectorys(&paths) == false)
            break;
        for(auto path : paths)
        {
            if(!hash.count(path))   //不存在才插入到队列
            {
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
                return nullptr;
            }
            else if(n==0)
            {
                std::cout<<"链接关闭\n";
                close(clientsock);
                return nullptr;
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
    return nullptr;
}

int main(int argc,char* argv[])
{
    //组织需要创建目录的个数 目录数组
    std::vector<std::string> paths;
    for(int i = 1;i<=N;i++)
    {
        std::stringstream ss;
        ss << UPLOAD_PATH;
        ss << std::to_string(i);
        ss << '/';
        paths.push_back(ss.str());
        Hxy_File::FileUtil(ss.str()).CreateDirectory();
    }
    Hxy_File::Socket s;
    //创建一个套接字数组
    std::vector<int> socks;
    for(int i = 1;i<=N;i++)
    {
        int clientsock = s.Getsocket();
        socks.push_back(clientsock);
        std::cout<<"clientsock : "<<clientsock<<std::endl;
    }
    //进行多个套接字连接
    for(int i = 0;i<N;i++)
    {
        if(!s.Connect(socks[i],ip,port))
        {
            std::cout<<"连接失败\n";
            return -1;
        }
    }
    std::vector<ThreadData> Datas;
    for(int i = 1;i<=N;i++)
    {   
        ThreadData data;
        std::string name = "thread : " + std::to_string(i);
        data.path = paths[i-1];
        data.sock = socks[i-1];
        data.name = name;
        Datas.push_back(data);
    }
    sleep(5);
    //创建多个线程，使用线程数组保存
    std::vector<pthread_t> threads(N);
    for(int i = 1;i<=N;i++)
    {
        pthread_create(&threads[i-1],nullptr,&Rountine,(void*)&Datas[i-1]);
    }
    for(int i = 0;i<N;i++)
    {
        pthread_join(threads[i],nullptr);
    }

    for(int i = 0;i<N;i++)
    {
        close(socks[i]);
    }
    return 0;
}