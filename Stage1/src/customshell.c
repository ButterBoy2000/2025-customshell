
/*name: stefania omoede ogun
sid: 2370091
I acknowledge the dcu academic integrity policy in this submitted work */



#include "customshell.h"
#include "commands.h"
#include <string.h>
int main(int argc, char *argv[]) 
{
    if(argv[1])
    {
       execute_file(argc,argv);

    }
	while(!feof(stdin)) 
	{

	  char cwd[1000]; //string store current working dir
	  getcwd(cwd, sizeof(cwd));  //command that gives absolute path to current dir (https://man7.org/linux/man-pages/man3/getcwd.3.html)

	  //pr("--------------------------------------------------------------------\n");
	  pr("%s> ", cwd);
	
	  char *buffer = NULL; //giving segmentation error when no enter just
	  size_t buffersize; 
	  if(getline(&buffer, &buffersize, stdin) == -1) //when no command given
	    {
		  puts("Failed to retrive commands/ No commands given");
		  buffer = NULL;
          continue;
	    } 
	

      if(buffer != NULL){ 


        //deleting newline that getline() generated
      	buffer[strcspn(buffer, "\n")] = 0; //(https://www.geeksforgeeks.org/removing-trailing-newline-character-from-fgets-input/)
        const char* del = " "; //separate commands based on space
        char *tokens[1000] = {0}; 
        int counter = 0;

        for(char *token = strtok(buffer, del); token; token = strtok(NULL, del))
          {
    	    tokens[counter] = token; //array of token (commands)
    	    ++counter;
          }




        counter = 0;
            if (strcmp(tokens[counter], "clr") == 0) {
                clr_command();
            }
            else if(strcmp(tokens[counter], "help") == 0)
            {
                help_command();   //need to give the more option                
            }
            else if(strcmp(tokens[counter], "pause") == 0)
            {
                pause_command();
            }
            else if(strcmp(tokens[counter], "quit") == 0)
            {
                quit_command();
            }


            if (strcmp(tokens[counter], "cd") == 0) {
                if(tokens[counter+1])
                {
                    cd_command(tokens[counter+1]);
                }

            }
                            // 3 cases, 1 ls -arg dir-> change dir check i

            else if(strcmp(tokens[counter], "ls") == 0) //try making it a command, it was wrong, supposed to be dir not ls, need to change 
            {
                char ls[1000];
                if((tokens[counter+1]) || (tokens[counter+2]))
                {
                    sprintf(ls,tokens[counter],tokens[counter+1], tokens[counter+2]);
                    system(ls);


                }
                else if(tokens[counter+1])
                {
                    sprintf(ls,tokens[counter],tokens[counter+1]);
                    system(ls);

                }
                else{
                    system(tokens[counter]);
                    system(ls);

                }  

            }

            else if(strcmp(tokens[counter], "environ") == 0)
            {
                 environ_command();
            }
            



            else if(strcmp(tokens[counter], "echo") == 0)//still need to do
            {  
                if(tokens[counter + 1])
                {
                    echo_command(tokens);

                }
                else
                {
                    puts("");

                }
                
            }


           free(buffer);


        }

   }


	return 0;
}

//fork my curr process, that creates a child process
//then u exec and it ovverides child process with given command 
//check if it is an internal command if not 
//bacground 
//external command tomorrow

//io rideraction friday
//background ex saturday, sunday
//everything should work, monday

