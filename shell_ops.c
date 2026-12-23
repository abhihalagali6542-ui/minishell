#include"shell_hdr.h"

LIST *external_commands = NULL;

void scan_input(char *prompt, char *input_string)
{
    extract_external_commands(external_commands);

    do{
        printf(ANSI_COLOR_GREEN "%s" ANSI_COLOR_RESET,prompt);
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
            printf("%s\n",command);
            int ret = check_command_type(command);
            if(ret == BUILTIN)
            {
                printf("BUILTIN\n");
            }
            else if(ret == EXTERNAL)
            {
                printf("EXTERNAL\n");
            }
            else
            {
                printf("\n[ ERROR ]Invalid cammand passed\n\n");
            }
        }
    }while(1);
}