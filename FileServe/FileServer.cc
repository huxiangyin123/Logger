#include"./data.hpp"
#include"./Server.hpp"


int main()
{
    Hxy_File::TcpServer* tsv = Hxy_File::TcpServer::GetInstance();
    tsv->RunThreadPool();
    tsv->start();


    // Hxy_File::FileInfo fi;
    // fi.filename = "log.txt";
    // fi.mtime = 1;
    // std::string body = "hello world";
    // fi.size = body.size();
    // fi.body = body;
    // Hxy_File::DataManager dm;
    // dm.Insert(fi);  
    return 0;
}