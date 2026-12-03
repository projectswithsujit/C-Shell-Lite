#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>	// lower
#include <direct.h> // _chdir, _mkdir, _rmdir
#include <errno.h>	// perror
#include <io.h>		// _access
#include "help.h"   // help (self_created)
#include "about.h"  // about (self_created)
#define ERROR "\033[0;41mError\033[0m"
#define SUCCESS "\033[0;42mSuccess\033[0m"

// global variable
char usrname[30] = {"root"};
char cd_dir[100];
int root_dir = 0; // 1 means true, 0 means false

// functions used
void intro();
void lower(char s[]);
void clearscr();
void username();
void list();
void date();
void time();
void ip();
void ping();
void version();
void sys();
void cd();
void md();
void rd();
void make();
void writer();
void edit(char filename[]);
void reader();
void remover();
void cd_back();
void about();
void help();
void diskinfo();
void tasks();
void end();
void checkCommand(char cmd[]);
void mainFn();

// intro function
void intro()
{
	FILE *fp;
	fp = fopen("intro.txt", "r");
	if (fp == NULL)
	{
		printf(ERROR " File cannot be opened.\n");
		return;
	}
	char ch;
	while ((ch = fgetc(fp)) != EOF)
	{
		printf("%c", ch);
	}
	printf("\n\n\n");
	fclose(fp);
}

// change to lower case
void lower(char s[])
{
	for (int i = 0; s[i] != '\0'; i++)
	{
		s[i] = tolower(s[i]);
	}
}

// clear screen function
void clearscr()
{
	system("cls");
	mainFn();
}

// username change function
void username()
{
	printf("Enter new username: ");
	scanf(" %[^\n]", usrname);
	mainFn();
}

// list function
void list()
{
	system("dir");
	mainFn();
}

// date function
void date()
{
	system("date");
	mainFn();
}

// time function
void time()
{
	system("time");
	mainFn();
}

// ip function
void ip()
{
	system("ipconfig");
	mainFn();
}

// ping function
void ping()
{
	char domain[100], ping[150] = {"ping "};
	printf("Enter domain: ");
	scanf("%s", domain);
	system(strcat(ping, domain));
	mainFn();
}

// version function
void version()
{
	system("ver");
	mainFn();
}

// sys function
void sys()
{
	system("systeminfo | findstr /B /C:\"OS Name\" /C:\"OS Version\" /C:\"OS Manufacturer\" /C:\"Product ID\" /C:\"System Type\"");
	mainFn();
}

// make file function
void make()
{
	char filename[100], extension[20];
	printf("Enter filename: ");
	scanf("%s", filename);

	printf("Enter file type (txt, c, pdf, etc): ");
	scanf("%s", extension);

	if (strlen(filename) != 0 && strlen(extension) != 0)
	{

		if (extension[0] == '.')
		{
			strcat(filename, extension);
		}
		else
		{
			strcat(filename, ".");
			strcat(filename, extension);
		}

		FILE *fp;
		fp = fopen(filename, "w");
		if (fp == NULL)
		{
			printf(ERROR " File didn't opened");
			mainFn();
		}
		char edit_choice;
		printf("Do you want to write in the file? (Y/N): ");
		scanf(" %c", &edit_choice);
		if (edit_choice == 'y' || edit_choice == 'Y')
		{
			edit(filename);
		}

		fclose(fp);

		mainFn();
	}
	else
	{
		printf("Filename or extension is missing");
		mainFn();
	}
}

// write in file function
void writer()
{
	char filename[100];
	printf("Enter filename you want to write with extension: ");
	scanf("%s", filename);
	edit(filename);
}

// edit in file function
void edit(char filename[])
{
	char text[1000];
	FILE *fp;
	fp = fopen(filename, "a");
	if (fp == NULL)
	{
		printf(ERROR " Some error occured!");
	}

	printf("Enter content: \n");
	printf("Enter paragraph (type 'EXIT' to stop):\n");

	while (1)
	{
		fgets(text, sizeof(text), stdin);

		// Stop when user types EXIT
		if (strncmp(text, "EXIT", 4) == 0)
		{
			break;
		}

		fputs(text, fp);
	}

	fclose(fp);
	mainFn();
}

// read file function
void reader()
{
	char filename[100];
	printf("Enter filename you want to read with extension: ");
	scanf("%s", filename);
	char text[100];
	FILE *fp;
	fp = fopen(filename, "r");
	if (fp == NULL)
	{
		printf(ERROR " Some error occured!\n");
		mainFn();
	}

	while (fgets(text, sizeof(text), fp) != NULL)
	{
		printf("%s", text);
	}

	fclose(fp);
	mainFn();
}

// remove file function
void remover()
{
	char filename[100];
	printf("Enter filename you want to read with extension: ");
	scanf("%s", filename);
	if (strcmp(filename, "about.txt") != 0 && strcmp(filename, "help.txt") != 0 && strcmp(filename, "intro.txt") != 0 && strcmp(filename, "main.c") != 0 && strcmp(filename, "main.exe") != 0)
	{
		if (remove(filename) == 0)
		{
			printf(SUCCESS " File successfully removed\n");
		}
		else
		{
			perror(ERROR "");
		}
	}
	else
	{

		printf(ERROR " Action Halted! This is a main file and cannot be deleted.\n");
	}
	mainFn();
}

// about function
void about()
{
	printf("%s", ABOUT_TEXT);
	mainFn();
}

// help function
void help()
{
	printf("%s", HELP_TEXT);
	mainFn();
}

// storage function
void diskinfo()
{
	printf("\nDisk / Storage Information:\n");
	printf("-----------------------------\n");
	system("wmic logicaldisk get Caption,Size,FreeSpace,FileSystem,VolumeName");
	mainFn();
}

// task-process function
void tasks()
{
	system("tasklist");
	mainFn();
}

// rename function
void rename_file()
{
	char oldName[100], newName[100];
	printf("Enter current file name with extension/folder name: ");
	scanf("%s", oldName);

	// Check if file/folder exists first
	if (_access(oldName, 0) != 0)
	{
		printf(ERROR " '%s' does not exist!\n", oldName);
	}
	else
	{
		printf("Enter new file name with extension/folder name: ");
		scanf("%s", newName);
		if (rename(oldName, newName) == 0)
		{
			printf(SUCCESS " Renamed successfully from '%s' to '%s'\n", oldName, newName);
		}
		else
		{
			printf(ERROR " Could not rename '%s'!\n", oldName);
		}
	}
	mainFn();
}

// exit function
void end()
{
	printf("\n---Thanks for using our service---\n");
	exit(0);
}

// check command function
void checkCommand(char cmd[])
{

	if (strcmp(cmd, "clear") == 0 || strcmp(cmd, "cls") == 0)
	{
		clearscr();
	}
	if (strcmp(cmd, "username") == 0)
	{
		username();
	}
	else if (strcmp(cmd, "ls") == 0 || strcmp(cmd, "list") == 0) 
	{
		list();
	}
	else if (strcmp(cmd, "date") == 0)
	{
		date();
	}
	else if (strcmp(cmd, "time") == 0)
	{
		time();
	}
	else if (strcmp(cmd, "ip") == 0)
	{
		ip();
	}
	else if (strcmp(cmd, "ping") == 0)
	{
		ping();
	}
	else if (strcmp(cmd, "version") == 0)
	{
		version();
	}
	else if (strcmp(cmd, "sys") == 0 || strcmp(cmd, "system") == 0)
	{
		sys();
	}
	else if (strcmp(cmd, "changedir") == 0 || strcmp(cmd, "nav") == 0 || strcmp(cmd, "chdir") == 0 || strcmp(cmd, "navigate") == 0)
	{
		cd();
	}
	else if (strcmp(cmd, "makedir") == 0 || strcmp(cmd, "mkdir") == 0)
	{
		md();
	}
	else if (strcmp(cmd, "removedir") == 0 || strcmp(cmd, "rmdir") == 0)
	{
		rd();
	}
	else if (strcmp(cmd, "make") == 0)
	{
		make();
	}
	else if (strcmp(cmd, "write") == 0)
	{
		writer();
	}
	else if (strcmp(cmd, "read") == 0)
	{
		reader();
	}
	else if (strcmp(cmd, "remove") == 0)
	{
		remover();
	}
	else if (strcmp(cmd, "rename") == 0)
	{
		rename_file();
	}
	else if (strcmp(cmd, "about") == 0)
	{
		about();
	}
	else if (strcmp(cmd, "help") == 0)
	{
		help();
	}
	else if (strcmp(cmd, "diskinfo") == 0)
	{
		diskinfo();
	}
	else if (strcmp(cmd, "task-process") == 0 || strcmp(cmd, "tasks") == 0 || strcmp(cmd, "process") == 0)
	{
		tasks();
	}
	else if (strcmp(cmd, "exit") == 0 || strcmp(cmd, "quit") == 0 || strcmp(cmd, "end") == 0)
	{
		end();
	}
	else
	{
		printf(ERROR " Invalid command, Use HELP to view list of commands\n");
		mainFn();
	}
}

// change directory function
void cd()
{
	char folderName[30];
	printf("Folder Name to direct? : ");
	scanf("%s", folderName);
	lower(folderName);
	if (strcmp(folderName, "..") == 0)
	{
		if (root_dir == 0)
		{
			printf("--Already in root directory--\n");
			mainFn();
		}
		else
		{
			if (_chdir("..") == 0)
			{

				cd_back();
				if (strlen(cd_dir) == 0)
				{
					root_dir = 0; // we are at root
				}
				else
				{
					root_dir = 1; // not root
				}

				mainFn();
			}
			else
			{
				perror(ERROR "");
				mainFn();
			}
		}
	}
	else
	{

		if (_chdir(folderName) == 0)
		{
			if (strlen(cd_dir) == 0) // cd_dir is empty
			{
				strcat(cd_dir, folderName);
			}
			else
			{
				strcat(cd_dir, "\\");
				strcat(cd_dir, folderName);
			}
			root_dir = 1; // meaning now our shell is not in root directory
			mainFn();
		}
		else
		{
			perror(ERROR "");
			mainFn();
		}
	}
}

// make directory function
void md()
{
	char md[103] = {'\0'};

	char folderName[30];

	printf("Folder Name? : ");
	scanf("%s", folderName);

	if (_mkdir(folderName) == 0)
	{
		printf(SUCCESS " Folder successfully created\n");
	}
	else
	{
		perror(ERROR "");
	}
	mainFn();
}

// cd_back function
void cd_back()
{

	char temp;
	int end;
	int length = strlen(cd_dir);
	for (int i = length - 1; i >= 0; i--)
	{
		temp = cd_dir[i];
		if (temp == '\\')
		{
			cd_dir[i] = '\0';
			return;
		}
	}
	cd_dir[0] = '\0';
}

// remove directory function
void rd()
{
	char rd[103] = {'\0'};

	char folderName[30];

	printf("Folder Name? : ");
	scanf("%s", folderName);

	if (_rmdir(folderName) == 0)
	{
		printf(SUCCESS " Folder successfully removed\n");
	}
	else
	{
		perror(ERROR "");
	}
	mainFn();
}

// main function
void mainFn()
{
	char cmd[30];
	printf("\n");
	if (root_dir == 0)
	{
		printf("%s/> ", usrname);
	}
	else
	{
		printf("%s/> ", cd_dir);
	}
	scanf("%s", cmd);
	lower(cmd);
	checkCommand(cmd);
}

// int main
int main()
{
	system("");
	intro();
	mainFn();
	return 0;
}
