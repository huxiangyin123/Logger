/*
    服务端数据管理模块
*/

#ifndef __M_DATAMANAGER_H__
#define __M_DATAMANAGER_H__
#include<unordered_map>
#include<mutex>
#include<thread>
#include"./util.hpp"

#define DOWNLOAD_PATH "./download/"

namespace Hxy_File
{
    //数据信息结构体
    typedef struct  FileInfo_t
    {
        FileInfo_t(){}
        FileInfo_t(const std::string& path)
        {
            Hxy_File::FileUtil fu(path); //打开文件 提取文件信息
            filename = fu.FileName();
            size = fu.FileSize();
            mtime = fu.LastMTime();
            if(fu.GetContent(&body) == false)
                std::cout<<"文件读取失败\n";
        }
        std::string filename; //文件名称
        size_t size; //文件大小
        time_t mtime; //最近修改时间
        std::string body; //文件内容
    }FileInfo;

    //数据管理实现
    class DataManager
    {
        public:
        DataManager()
        {
            _downloac_path = DOWNLOAD_PATH;
            Hxy_File::FileUtil fu(_downloac_path);
            fu.CreateDirectory();
            std::cout<<"DataManager 初始化\n";
        }
        ~DataManager()
        {
        }       
        //FileInfo写入文件当中
        bool Insert(const FileInfo& info)
        {
            std::string path = _downloac_path+info.filename;
            if(Hxy_File::FileUtil(path).Exists())  //判断文件是否存在
            {
                //如果文件在当前文件夹存在，则判断是否已经被修改过
                Hxy_File::FileUtil fu(path);
                //获取文件的唯一标识
                std::string Tag1 = info.filename+std::to_string(info.size)+std::to_string(info.mtime);
                std::string Tag2 = fu.FileName()+std::to_string(fu.FileSize())+std::to_string(fu.LastMTime());
                if(Tag1 == Tag2)    //不需要修改
                {
                    return true;
                }
            }
            //对文件进行写入
            std::unique_lock<std::mutex> mutex(_mtx);   //加锁
            Hxy_File::FileUtil fu(path);
            if(fu.SetContent(info.body) == false)//将数据写入到指定文件当中
            {
                std::cout<<"数据写入失败"<<std::endl;
                return false;       
            }
            std::cout<<"文件写入成功"<<std::endl;
            return true;
        }
        private:
        std::string _downloac_path;    //文件操作对象
        std::mutex _mtx;    //互斥锁
    };
}

#endif