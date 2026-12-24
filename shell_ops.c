#include"shell_hdr.h"

//-----------------------------------------------------------------------------------------------------------------//

LIST *external_commands = NULL;
int pid;

extern char *prompt;
void signal_handler(int sig_num)
{
	// display_prompt(prompt);
	if(sig_num == SIGINT)
	{
		if(pid ==0)
		printf("%s","MINISHELL");
		// display_prompt(prompt);
	}
    else if(sig_num == SIGTSTP)
    {

    }
}

void scan_input(char *prompt, char *input_string)
{
    signal(SIGINT,signal_handler);
    signal(SIGTSTP,signal_handler);
    extract_external_commands(&external_commands);
    
    do{
        display_prompt(prompt);

        scanf(" %[^\n]",input_string);
        if((strncmp(input_string,"PS1=",4)==0))
        {
            if(strchr(input_string,' ')!=NULL)
            {
                printf("\n[ ERROR ] Invalid input\nUsage: PS1=NEW_PROMPT\n\n");
                continue;
            }
            strcpy(prompt,input_string+4);
        }
        else
        {
            char *command = get_command(input_string);
            // printf("%s\n",command);
            int ret = check_command_type(command);
            switch(ret)
            {
                case BUILTIN:
                    execute_internal_commands(input_string);
                break;

                case EXTERNAL:
                pid = fork();
                if(pid==0)
                {
                    signal(SIGINT,SIG_DFL);
                    signal(SIGTSTP,SIG_DFL);
                    execute_external_commands(input_string);
                }
                else if(pid > 0)
                {
                    wait(NULL);
                }
                break;

                default:
                    printf("\n[ ERROR ]Invalid cammand passed\n\n");
            }
        }
        pid = 0;
    }while(1);
}

//-----------------------------------------------------------------------------------------------------------------//
