#include"shell_hdr.h"

//-----------------------------------------------------------------------------------------------------------------//

char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval", "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source", 
					"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help",NULL};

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
	for(int i=0;builtins[i]!=NULL;i++)
	{
		if(strcmp(command,builtins[i])==0)
			return BUILTIN;
		// printf("%s\n",builtins[i]);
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
	int i=0,cmd_size=1,pipe_flag=0,cmd_indx[50];
	char *argv[50];

	int argc = convert_1D_to_2D(argv,input_string);
	
	cmd_indx[0] = i;
	for(i=0;i<argc;i++)
	{
		if(strcmp(argv[i],"|")==0)
		{
			pipe_flag=1;
			argv[i]=NULL;
			cmd_indx[cmd_size++] = i+1;
		}
	}

	if(pipe_flag == 0)
		execvp(argv[0],argv);
	else
		pipe_execvp(argv,cmd_indx,cmd_size);
}

//-----------------------------------------------------------------------------------------------------------------//

int convert_1D_to_2D(char *argv[],char *input_string)
{
	char buffer[50];
	int j=0,argc=0;
	for(int i=0;input_string[i]!=0;i++)
	{
		if(input_string[i]==' ')
		{
			buffer[j]='\0';
			argv[argc] = malloc(strlen(buffer)+1);
			strcpy(argv[argc],buffer);
			j=0;
			argc++;
		}
		else
		{
			buffer[j++]=input_string[i];
		}
	}
	if(j>0)
	{
		buffer[j]='\0';
		argv[argc] = malloc(strlen(buffer)+1);
		strcpy(argv[argc],buffer);
		argc++;
	}
	argv[argc]=NULL;
	return argc;
}

//-----------------------------------------------------------------------------------------------------------------//

void pipe_execvp(char *argv[],int *cmd_indx,int cmd_size)
{
	int stdin = dup(0);
	int stdout = dup(1);

	int fd[2];
	for(int i=0;i<cmd_size;i++)
	{
		if(i < cmd_size-1)
		{
			if(pipe(fd)==-1)
				return;
		}

		int pid = fork();
		if(pid > 0)
		{
			if(i < cmd_size-1)
			{
				close(fd[1]);
				dup2(fd[0],0);
				close(fd[0]);
			}
			wait(NULL);
		}
		else if(pid == 0)
		{
			if(i < cmd_size-1)
			{
				close(fd[0]);
				dup2(fd[1],1);
			}
			execvp(argv[cmd_indx[i]],argv+cmd_indx[i]);
		}	
	}
	dup2(stdin,0);
	dup2(stdout,1);
	close(stdin);
	close(stdout);
}

//-----------------------------------------------------------------------------------------------------------------//
