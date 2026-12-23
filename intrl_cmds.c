#include"shell_hdr.h"

char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval", "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source", 
					"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help"};

char *get_command(char *input_string)
{
	char cmd[50];
	sscanf(input_string,"%s",cmd);
	printf("%s\n",cmd);
	char *command = malloc(strlen(cmd));
	strcpy(command,cmd);
	return command;
}

int check_command_type(char *command)
{
	for(int i=0;builtins[i]!=0;i++)
	{
		if(strcmp(command,builtins[i])==0)
			return BUILTIN;
	}
	return EXTERNAL;
}

void extract_external_commands(LIST *external_commands)
{
	char buffer[50];

	int fd = open("extrl_cmds.txt",O_RDONLY);
	while(fscanf(fd,"%[^\n]",buffer)==1)
	{
		printf("%s ",buffer);
	}
	//open file in read mode and read till \n
	//store in sll 
}
