
/* stefania omoede ogun
sid: 2370091
I acknowledge the dcu academic integrity policy in this submitted work */

#include "commands.h"

//function prototype in command.h
extern char **environ; 



int clr_command() { 
    system("clear"); 
    return 0;
}

int pause_command()
{
    puts("Operation paused. Press 'ENTER' to continue ");
    getchar();
    puts("Resumming Operation..\n");
    return 0;
}

void quit_command()
{
    puts("Exiting the shell...");
    sleep(1.5);
    exit(1);
}

int help_command()
{
    int count;
    FILE *help;
    help = fopen("../manual/man.txt","r");
    if(help){
        while((count = getc(help)) != EOF)
            putchar(count);
        fclose(help);  
    }
    puts("\nEND...\n");
    return 0;
}

int cd_command(char* path){
    chdir(path);  //<unistd.h> library (https://man7.org/linux/man-pages/man2/chdir.2.html)
    return 0;

}

int environ_command()
{
   for (int i = 0; environ[i] != NULL; i++)
   {
      printf("%s\n",environ[i]);    
   }
   puts("");
   return 0;
}

void echo_command(char **string)
{
  //  int i = 0;
   // char *quote = "\"";

  int i = 0;


  while(string[i + 1])
  {

    char *word = string[i + 1]; //starting from after echo
    int j = 0;

    while(word[j]) //going word for words (need this to remove quatation in case)
    {
        if(word[j] != '"') //if chr is not quatation 
        {
           pr("%c",word[j]); //gets printed
        }
        ++j;
    }
        ++i;
        pr(" "); //after each word a space is added
   

  }
  puts("");


}

char execute_file(int argc, char *argv[])
{   char execute[10000]; //make a char with make length 10k
    FILE *commands;
    commands = fopen(argv[1],"r"); //opening the man file to read only if path change need to manually change it
    
    while(fgets(execute,10000,commands))
        {
            execute[strcspn(execute, "\n")] = 0;
            char *tokens[1000] = {0};
            int counter = 0;
            tokenize(execute,tokens);
            if(tokens[counter + 1])
            {
                if (strcmp(tokens[counter], "cd") == 0) {
                       cd_command(tokens[counter+1]);
                    }

                
                else if(strcmp(tokens[counter], "echo") == 0)//still need to do
                {  
                    echo_command(tokens);
                }

                else if(strcmp(tokens[counter], "ls") == 0) //try making it a command, it was wrong, supposed to be dir not ls, need to change 
                {
                   char ls[1000];
                   if(tokens[counter+2])
                   {
                       sprintf(ls,tokens[counter],tokens[counter+1], tokens[counter+2]);
                       system(ls);

                    }
                    else
                    {
                       sprintf(ls,tokens[counter],tokens[counter+1]);
                       system(ls);

                   }

                }


            }


            else
            {
                call_commands(execute);
            }
              
        }


    fclose(commands);  
    puts(" ");
    return *execute;

}



int call_commands(char* line)
{
    if (strcmp(line, "clr") == 0) {
        clr_command();
    }
    else if(strcmp(line, "help") == 0)
    {
        help_command();   //need to give the more option                
    }
    else if(strcmp(line, "pause") == 0)
    {
        pause_command();
    }
    else if(strcmp(line, "quit") == 0)
    {
        quit_command();
    }
    else if(strcmp(line, "environ") == 0)
    {
        environ_command();
    }
    else if(strcmp(line, "echo") == 0)
    {
        puts("");

    }
    else if(strcmp(line, "ls") == 0)
    {
        char ls[1000];
        system(line);
        system(ls);


    }


            
    return 0;

}


char **tokenize(char *buffer,char** tokens) //token maker
{
    buffer[strcspn(buffer, "\n")] = 0;
    const char* del = " ";
    int counter = 0;
    for(char *token = strtok(buffer, del); token; token = strtok(NULL, del))
        {
        tokens[counter] = token; //array of token (commands)
        ++counter;
        }

    return tokens;

}

 void output_arg(char **tokens)
{
    if(strcmp(tokens[0], "help") == 0)
    {

    }
    else if(strcmp(tokens[0], "environ") == 0)
    {

    }
    else if(strcmp(tokens[0], "echo") == 0)
    {

    }

    else{
        int in = 0;  

        if ((strcmp(tokens[in + 1], ">") == 0)) {
        if (tokens[in + 2] == NULL) {
        perror("No file  for redirection.");
        } else {
        FILE *file = freopen(tokens[in + 2], "w", stdout);
        if (file == NULL) {
            puts("Couldn't open output file.");
        }
        }

        } 

        else if ((strcmp(tokens[in + 1], ">>") == 0)) {
         if (tokens[in + 2] == NULL) {
         puts("No file  for redirection.");
        } else {

        FILE *file = freopen(tokens[in + 2], "a", stdout);
        if (file == NULL) {
            puts("Couldn't open output file.");
        }
        }
        }

    }

}

void  output_args(char **tokens)
{

    if(strcmp(tokens[0], "help") == 0)
    {

    }
    else if(strcmp(tokens[0], "environ") == 0)
    {

    }
    else if(strcmp(tokens[0], "echo") == 0)
    {

    }

    else{
        int in = 0;  

        if ((strcmp(tokens[in + 2], ">") == 0)) {
        if (tokens[in + 3] == NULL) {
        perror("No file  for redirection.");
        } else {
        FILE *file = freopen(tokens[in + 3], "w", stdout);
        if (file == NULL) {
            puts("Couldn't open output file.");
        }
        }

        } 

        else if ((strcmp(tokens[in + 2], ">>") == 0)) {
         if (tokens[in + 3] == NULL) {
         puts("No file  for redirection.");
        } else {

        FILE *file = freopen(tokens[in + 3], "a", stdout);
        if (file == NULL) {
            puts("Couldn't open output file.");
        }
        }
        }

    }


}


