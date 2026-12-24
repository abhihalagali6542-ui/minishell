#include"shell_hdr.h"

//-----------------------------------------------------------------------------------------------------------------//

char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval", "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source", 
					"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help"};

//-----------------------------------------------------------------------------------------------------------------//

void display_prompt(char *prompt)
{
	char buffer[50];
		getcwd(buffer,50);
        printf(ANSI_COLOR_GREEN "%s"":~" ANSI_COLOR_RESET,prompt);
        printf(ANSI_COLOR_BLUE "%s" ANSI_COLOR_RESET,buffer);
        printf("$ ");
}

//-----------------------------------------------------------------------------------------------------------------//

char *get_command(char *input_string)
{
	char cmd[50];
	sscanf(input_string,"%s",cmd);
	// printf("%s\n",cmd);
	char *command = malloc(strlen(cmd));
	strcpy(command,cmd);
	return command;
}

//-----------------------------------------------------------------------------------------------------------------//

int check_command_type(char *command)
{
	for(int i=0;builtins[i]!=0;i++)
	{
		if(strcmp(command,builtins[i])==0)
			return BUILTIN;
	}
	extern LIST *external_commands;
	LIST *temp = external_commands;
	while(temp!=NULL)
	{
		// printf("%s\n",temp->command);
		if(strcmp(temp->command,command)==0)
			return EXTERNAL;

		temp = temp->next;
	}
	return NO_COMMAND;
}

//-----------------------------------------------------------------------------------------------------------------//

void extract_external_commands(LIST **external_commands)
{
	char buffer[50],ch;
	int i=0;

	int fd = open("extrl_cmds.txt",O_RDONLY);
	while(read(fd,&ch,1)==1)
	{
		if(ch == '\n')
		{
			buffer[i]='\0';
			insert_cmd(external_commands,buffer);
			i=0;
		}
		else
		{
			buffer[i++]=ch;
		}
	} 
	if(i>0)
	{
		buffer[i]='\0';
		insert_cmd(external_commands,buffer);
	}
}

//-----------------------------------------------------------------------------------------------------------------//

int insert_cmd(LIST **external_commands,char *buffer)
{
	LIST *new_command = malloc(sizeof(LIST));
	new_command->command = malloc(strlen(buffer)+1);
	strcpy(new_command->command,buffer);
	new_command->next = NULL;
	
	if(*external_commands == NULL)
	{
		*external_commands = new_command;
		return SUCCESS;
	}
	LIST *temp = *external_commands;
	while(temp!=NULL && temp->next!=NULL)
	{
		temp = temp->next;
	}
	temp->next = new_command;
	return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

void execute_internal_commands(char *input_string)
{
	if(strncmp(input_string,"cd ",3)==0)
	{
		chdir(input_string+3);
	}
	else if(strcmp(input_string,"pwd")==0)
	{
		char buffer[50];
		getcwd(buffer,50);
		printf("%s\n",buffer);
	}
	else if(strcmp(input_string,"exit")==0)
	{
		exit(0);
	}
}

//-----------------------------------------------------------------------------------------------------------------//

void execute_external_commands(char *input_string)
{
	//convert input_string (1D) to 2D then use execp() syscall
	//if pipe is there use n_pipe or else single pipe
}