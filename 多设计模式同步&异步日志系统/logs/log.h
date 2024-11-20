#ifndef __M_LOG_H__
#define __M_LOG_H__


#include "Logger.hpp"
#include "util.hpp"

namespace Hxy_Log
{
    //提供获取全局日志器接口，避免用户自己调用单例对象
    Logger::ptr getLogger(const std::string& name)
    {
        return Hxy_Log::LoggerManager::GetInstance().getLogger(name);
    }

    Logger::ptr rootLogger()
    {
        return Hxy_Log::LoggerManager::GetInstance().rootLogger();
    }

    //使用宏函数对日志器的接口进行代理(代理模式)
    #define debug(fmt,...) debug(__FILE__,__LINE__,fmt,##__VA_ARGS__)
    #define info(fmt,...) info(__FILE__,__LINE__,fmt,##__VA_ARGS__)
    #define warn(fmt,...) warn(__FILE__,__LINE__,fmt,##__VA_ARGS__)
    #define error(fmt,...) error(__FILE__,__LINE__,fmt,##__VA_ARGS__)
    #define fatal(fmt,...) fatal(__FILE__,__LINE__,fmt,##__VA_ARGS__)

    //提供宏函数，直接通过默认的日志器进行标准输出打印（不用获取日志器）
    #define DEBUG(fmt,...) Hxy_Log::rootLogger()->debug(fmt,##__VA_ARGS__)
    #define INFO(fmt,...) Hxy_Log::rootLogger()->info(fmt,##__VA_ARGS__)
    #define WARN(fmt,...) Hxy_Log::rootLogger()->warn(fmt,##__VA_ARGS__)
    #define ERROR(fmt,...) Hxy_Log::rootLogger()->error(fmt,##__VA_ARGS__)
    #define FATAL(fmt,...) Hxy_Log::rootLogger()->fatal(fmt,##__VA_ARGS__)


}


#endif