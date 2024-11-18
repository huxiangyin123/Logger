#include "util.hpp"
#include "Level.hpp"
#include "message.hpp"
#include "format.hpp"
#include "LogSink.hpp"
#include "Logger.hpp"

enum class TimeGap
{
    GAP_SECOND,
    GAP_MINUTE,
    GAP_HOUR,
    GAP_DAY
};

//以时间间隔进行文件滚动
class RollByTimeSink : public Hxy_Log::LogSink
{
public:
    // 需要传入指定文件的文件路径,并打开文件，把操作句柄管理起来
    RollByTimeSink(const std::string &basename,TimeGap gap_type)
        :_basename(basename)
    {
        switch (gap_type)
        {
            case TimeGap::GAP_SECOND : _gap_size = 1;break;
            case TimeGap::GAP_MINUTE : _gap_size = 60;break;
            case TimeGap::GAP_HOUR : _gap_size = 3600;break;
            case TimeGap::GAP_DAY : _gap_size = 3600*24;break;
        }
        _cur_gap = _gap_size == 1?Hxy_Log::util::date::GetTime():Hxy_Log::util::date::GetTime()%_gap_size;
        std::string pathname = _CreateNewFile();
        Hxy_Log::util::file::CreateDirectory(Hxy_Log::util::file::Path(pathname));
        _ofs.open(pathname,std::ios::binary | std::ios::app);  
        assert(_ofs.is_open());
    }
    virtual void log(const char *data, size_t len)
    {
        size_t cur = Hxy_Log::util::date::GetTime();
        if(_cur_gap != cur%_gap_size)
        {
            _ofs.close();
            std::string pathname = _CreateNewFile();
            _ofs.open(pathname,std::ios::binary | std::ios::app);  
            assert(_ofs.is_open());
        }
        _ofs.write(data,len);
        assert(_ofs.good());
    }
private:
        std::string _CreateNewFile()
        {
            time_t t = Hxy_Log::util::date::GetTime();
            struct tm tm;
            localtime_r(&t,&tm);
            std::stringstream ss;
            ss<<_basename;
            ss<<tm.tm_year;
            ss<<tm.tm_mon;
            ss<<tm.tm_mday;
            ss<<tm.tm_hour;
            ss<<tm.tm_min;
            ss<<tm.tm_sec;
            ss<<".log";
            return ss.str();
        }

private:
    std::string _basename; // 文件路径名称
    std::ofstream _ofs;    // 操作句柄
    size_t _cur_gap;    //当前时间间隔
    size_t _gap_size;   //需要指定时间间隔大小
};

int main()
{
    std::unique_ptr<Hxy_Log::LoggerBuilder> ptr(new Hxy_Log::LocalLoggerBuilder());
    ptr->BuildLoggerName("sync-logger");
    ptr->BuildLoggerType(Hxy_Log::LoggerType::SYNCTYPE);
    ptr->BuildLoggerValue(Hxy_Log::LogLevel::value::WARN);
    ptr->BuildFormatter();
    ptr->BuildSink<Hxy_Log::StdOutSink>();
    ptr->BuildSink<Hxy_Log::FileSink>("./logfile/test.log");
    ptr->BuildSink<Hxy_Log::RollFillSizeSink>("./logfile/roll-", 1024 * 1024);
    Hxy_Log::Logger::ptr logger = ptr->build();

    logger->debug(__FILE__,__LINE__,"%s","日志测试");
    logger->info(__FILE__,__LINE__,"%s","日志测试");
    logger->warn(__FILE__,__LINE__,"%s","日志测试");
    logger->error(__FILE__,__LINE__,"%s","日志测试");
    logger->fatal(__FILE__,__LINE__,"%s","日志测试");

    int i = 0, count = 0;
    while (i < 1024 * 1024 * 10)
    {
        logger->fatal(__FILE__,__LINE__,"%s - %d","日志测试",count++);
        i += 50;
    }

    // std::string name = "test.cc";
    // Hxy_Log::LogLevel::value limte = Hxy_Log::LogLevel::value::WARN;
    // Hxy_Log::Formatter::ptr ft(new Hxy_Log::Formatter("[%d{%H:%M:%S}][%t][%c][%f:%l][%p]%T%m%n"));
    // Hxy_Log::LogSink::ptr logptr1 = Hxy_Log::LogSinkFactory::create<Hxy_Log::StdOutSink>();
    // Hxy_Log::LogSink::ptr logptr2 = Hxy_Log::LogSinkFactory::create<Hxy_Log::FileSink>("./logfile/test.log");
    // Hxy_Log::LogSink::ptr logptr3 = Hxy_Log::LogSinkFactory::create<Hxy_Log::RollFillSizeSink>("./logfile/roll-", 1024 * 1024);
    // std::vector<Hxy_Log::LogSink::ptr> sinks = {logptr1,logptr2,logptr3};
    // std::unique_ptr<Hxy_Log::Logger> logger(new Hxy_Log::SyncLogger(name,limte,ft,sinks));
    // logger->debug(__FILE__,__LINE__,"%s","日志测试");
    // logger->info(__FILE__,__LINE__,"%s","日志测试");
    // logger->warn(__FILE__,__LINE__,"%s","日志测试");
    // logger->error(__FILE__,__LINE__,"%s","日志测试");
    // logger->fatal(__FILE__,__LINE__,"%s","日志测试");

    // int i = 0, count = 0;
    // while (i < 1024 * 1024 * 10)
    // {
    //     logger->fatal(__FILE__,__LINE__,"%s - %d","日志测试",count++);
    //     i += 50;
    // }

    // Hxy_Log::LogMsg lg(Hxy_Log::LogLevel::value::FATAL, "main.c", 53, "format测试...", "fortmat日志器");
    // Hxy_Log::Formatter ft;
    // std::string str = ft.format(lg);
    // // Hxy_Log::LogSink::ptr logptr1 = Hxy_Log::LogSinkFactory::create<Hxy_Log::StdOutSink>();
    // // Hxy_Log::LogSink::ptr logptr2 = Hxy_Log::LogSinkFactory::create<Hxy_Log::FileSink>("./logfile/test.log");
    // // Hxy_Log::LogSink::ptr logptr3 = Hxy_Log::LogSinkFactory::create<Hxy_Log::RollFillSizeSink>("./logfile/roll-", 1024 * 1024);
    // Hxy_Log::LogSink::ptr logptr4 = Hxy_Log::LogSinkFactory::create<RollByTimeSink>("./logfile/roll-", TimeGap::GAP_SECOND);
    // int count = 0;
    // size_t sz = Hxy_Log::util::date::GetTime();
    // while(Hxy_Log::util::date::GetTime() < sz+5)
    // {
    //     std::string tmp = std::to_string(count++) + str;
    //     logptr4->log(tmp.c_str(),tmp.size());
    // }
    // logptr1->log(str.c_str(), str.size());
    // logptr2->log(str.c_str(), str.size());
    // int i = 0, count = 0;
    // while (i < 1024 * 1024 * 10)
    // {
    //     std::string tmp = std::to_string(count++) + str;
    //     logptr3->log(tmp.c_str(), tmp.size());
    //     i += tmp.size();
    // }
    // std::cout<<std::this_thread::get_id()<<std::endl;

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
