#include"util.hpp"
#include"data.hpp"
#include "Client.hpp"

#define BACKUPPATH "./backup.dat"
#define BACKUPFILE "./backup"
int main()
{
	Hxy_Cloud::client client(BACKUPFILE, BACKUPPATH);
	client.RunModule(); 
	return 0;
}