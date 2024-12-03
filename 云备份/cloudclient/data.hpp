#pragma once

#ifndef __M_DATAMANAGER_H__
#define __M_DATAMANAGER_H__
#include<unordered_map>
#include<cassert>
#include<thread>
#include"util.hpp"

namespace Hxy_Cloud
{
    //数据管理实现
    class DataManager
    {
    public:
        DataManager(const std::string& back_up)
        {
            _backup_path = back_up;
            InitLoad();
        }
        ~DataManager()
        {
        }
        int Split(const std::string& str, const std::string& sep,std::vector<std::string>* ret)
        {
            int pos = 0, idx = 0, count = 0;
            while (1)
            {
                //字符串分割 -- 1.找到sep位置,从idx位置开始查找，找到的位置返回给pos
                pos = str.find(sep, idx);
                if (pos == std::string::npos)
                    break;
                if (pos == idx)
                {
                    idx = pos + sep.size();
                    continue;
                }
                //如 abc abc abc  -> 从a的位置开始找，pos在第一个空格上，则pos = 3
                //将查找的字符串进行切割 -- 开始位置和截取长度
                ret->push_back(str.substr(idx, pos - idx));
                idx = pos + sep.size();
                count++;
            }
            if (pos == std::string::npos)
            {
                ret->push_back(str.substr(idx));
                count++;
            }
            return count;
        }
        //初始化数据存储文件
        bool InitLoad()
        {
            std::string back_up;
            Hxy_Cloud::FileUtil fu(_backup_path);
            fu.GetContent(&back_up);
            std::vector<std::string> v1;
            Split(back_up,"\n",&v1);
            for (auto& str:v1)
            {
                //b.txt b.txt-123456
                std::vector<std::string> v2;
                Split(str," ",&v2);
                if (v2.size() != 2)
                    continue;
                _table[v2[0]] = v2[1];
            }
            return true;
        }
        //数据持久化存储
        bool Storage()
        {
            std::stringstream ss;
            auto it = _table.begin();
            for (;it != _table.end();it++)
            {
                ss << it->first << " " << it->second << "\n";
            }
            Hxy_Cloud::FileUtil fu(_backup_path);
            fu.SetContent(ss.str());
            return true;
        }
        //将BackUpInfo数据插入表中
        bool Insert(const std::string& key, const std::string& val)
        {
            _table[key] = val;
            Storage();
            return true;
        }
        //更新数据
        bool Update(const std::string& key, const std::string& val) {
            _table[key] = val;
            Storage();
            return true;
        }
        //通过url获取BackUpInfo
        bool GetOneByKey(const std::string& key, std::string* val) {
            auto it = _table.begin();
            for (;it!=_table.end();++it)
            {
                if (it->first == key)
                {
                    *val = it->second;
                    return true;
                }
            }
            return false;
        }
    private:
        std::string _backup_path;    //文件操作对象
        std::unordered_map<std::string, std::string> _table;  //文件访问url和数据结构体映射表
        std::thread _thread;
    };
}

#endif
