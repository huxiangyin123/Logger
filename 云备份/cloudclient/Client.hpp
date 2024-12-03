#pragma once

#ifndef __M_CLIENT_H__
#define __M_CLIENT_H__
#include"util.hpp"
#include"data.hpp"
#include"httplib.h"
#include<windows.h>

#define SERVER_IP "139.9.209.130"
#define SERVER_PORT 8888

namespace Hxy_Cloud
{
	class client
	{
	private:
		std::string GetfileIdentify(const std::string& filename)//获取文件的唯一标识
		{
			Hxy_Cloud::FileUtil fu(filename);
			std::stringstream ss;
			ss << fu.FileName() << "-" << fu.FileSize() << "-" << fu.LastMTime();
			return ss.str();
		}
		bool Upload(const std::string& filename)
		{
			//读取文件数据
			Hxy_Cloud::FileUtil fu(filename);
			std::string body;
			fu.GetContent(&body);
			//创建客户端
			httplib::MultipartFormData data;
			data.content = body;
			data.filename = fu.FileName();
			data.name = "file"; //文件唯一标识
			data.content_type = "application/octet-stream"; //以二进制流的文件类型
			httplib::MultipartFormDataItems items;
			items.push_back(data);
			//客户端进行upload
			httplib::Client client(SERVER_IP, SERVER_PORT);
			auto res = client.Post("/upload", items);
			if (res == nullptr || res->status != 200)
			{
				std::cout << "文件上传失败\n";
				return false;
			}
			std::cout << "文件上传成功\n";
			return true;
		}
		bool IsNeedUpload(const std::string& filename)
		{
			//判断一个文件是非需要进行上传
			std::string id;
			if (_data->GetOneByKey(filename, &id) != false)
			{
				//获取文件的唯一标识 如果获取失败则证明需要上传
				//获取成功判断上次上传的文件唯一标识和这次上传文件的唯一标识是非一致，一致则不需要上传
				std::string newid = GetfileIdentify(filename);
				if (newid == id) return false;
			}
			Hxy_Cloud::FileUtil fu(filename);
			if (time(nullptr) - fu.LastMTime() < 3)
				return false;		//判断这个文件的修改时间和上传的修改时间是非大于三秒
			//如果小于三秒证明可能这个文件正在被写入
			//更严谨的方法是需要判断这个文件是非被进程占用，战占用则不修改
			std::cout << filename << "文件需要上传\n";
			return true;
		}
	public:
		client(const std::string& back_dir, const std::string& back_file)
		{
			_back_dir = back_dir;
			_data = new Hxy_Cloud::DataManager(back_file);
		}
		bool RunModule()
		{
			while (1)
			{
				//1.遍历需要上传的备份文件
				Hxy_Cloud::FileUtil fu(_back_dir);
				std::vector<std::string> filename;
				fu.GetDirectorys(&filename);
				//2.逐个判断是非需要上传 进行上传文件
				for (auto f : filename)
					if (IsNeedUpload(f))
						if (Upload(f))
							_data->Insert(f, GetfileIdentify(f));
				//3.将上传的文件和唯一标识插入到_data中
				Sleep(1);
				//std::cout << "--------------loop end-------------\n";
			}
			return true;
		}
	private:
		std::string _back_dir;
		Hxy_Cloud::DataManager* _data;
	};
}


#endif