#include"util.hpp"
#include"Level.hpp"
#include"message.hpp"
#include"format.hpp"
#include"LogSink.hpp"

int main()
{
    Hxy_Log::LogMsg lg(Hxy_Log::LogLevel::value::FATAL,"main.c",53,"format测试...","fortmat日志器");
    Hxy_Log::Formatter ft;
    std::string str = ft.format(lg);
    Hxy_Log::LogSink::ptr logptr1 = Hxy_Log::LogSinkFactory::create<Hxy_Log::StdOutSink>();
    Hxy_Log::LogSink::ptr logptr2 = Hxy_Log::LogSinkFactory::create<Hxy_Log::FileSink>("./logfile/test.log");
    Hxy_Log::LogSink::ptr logptr3 = Hxy_Log::LogSinkFactory::create<Hxy_Log::RollFillSizeSink>("./logfile/roll-",1024*1024);
    logptr1->log(str.c_str(),str.size());
    logptr2->log(str.c_str(),str.size());
    int i = 0,count = 0;
    while(i<1024*1024*10)
    {
        std::string tmp = std::to_string(count++) + str;
        logptr3->log(tmp.c_str(),tmp.size());
        i+=tmp.size();
    }
    //std::cout<<std::this_thread::get_id()<<std::endl;

    // std::cout<<Hxy_Log::LogLevel::ToString(Hxy_Log::LogLevel::value::DEBUG)<<std::endl;
    // std::cout<<Hxy_Log::LogLevel::ToString(Hxy_Log::LogLevel::value::INFO)<<std::endl;
    // std::cout<<Hxy_Log::LogLevel::ToString(Hxy_Log::LogLevel::value::WARN)<<std::endl;
    // std::cout<<Hxy_Log::LogLevel::ToString(Hxy_Log::LogLevel::value::ERROR)<<std::endl;
    // std::cout<<Hxy_Log::LogLevel::ToString(Hxy_Log::LogLevel::value::FATAL)<<std::endl;
    // std::cout<<Hxy_Log::LogLevel::ToString(Hxy_Log::LogLevel::value::OFF)<<std::endl;
    // std::cout<<Hxy_Log::LogLevel::ToString(Hxy_Log::LogLevel::value::UNKNOW)<<std::endl;

    // std::cout<<Hxy_Log::util::date::GetTime()<<std::endl;
    // std::string pathname = "./abc/abc/a.txt";
    // Hxy_Log::util::file::CreateDirectory(Hxy_Log::util::file::Path(pathname));
    return 0;
}
