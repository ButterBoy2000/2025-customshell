
/*name: stefania omoede ogun
sid: 2370091
I acknowledge the dcu academic integrity policy in this submitted work */

#include "commands.h"

int main(int argc, char *argv[]) 
{
//--------------------------------------------------
    //batchfile
    if(argv[1]) //while starting the shell, see if theres argv 1
    {
       execute_file(argc,argv); //if true, execute this function

    }
//------------------------------------------------------------------------------------------

	while(!feof(stdin)) 
	{

	  char cwd[1000]; //string store current working dir
	  getcwd(cwd, sizeof(cwd));  //command that gives absolute path to current dir (https://man7.org/linux/man-pages/man3/getcwd.3.html)

	  pr("--------------------------------------------------------------------\n");
	  pr("%s)$", cwd);
	
	  char *buffer = NULL; 
	  size_t buffersize; 
	  if(getline(&buffer, &buffersize, stdin) == -1) 
	    {
		  puts("Failed to retrive commands/ No commands given");
		  buffer = NULL;
          continue;
	    }

      else if(buffer[0] == '\n') 
        {
           continue;
        }

	

      if(buffer != NULL){ 


        
      	buffer[strcspn(buffer, "\n")] = 0; //(https://www.geeksforgeeks.org/removing-trailing-newline-character-from-fgets-input/)
        const char* del = " "; //separate commands based on space
        char *tokens[1000] = {0}; 
        int counter = 0;

        for(char *token = strtok(buffer, del); token; token = strtok(NULL, del))
          {
    	    tokens[counter] = token; //array of token (commands)
    	    ++counter;
          }




//------------------------------------------------------------------------------------------------
          //io riderection


      if(tokens[1] && ((strcmp(tokens[1], ">")|| strcmp(tokens[1],">>"))))
      {
         output_arg(tokens);
      }


      else if(tokens[2] && ((strcmp(tokens[2], ">")|| strcmp(tokens[2],">>"))))
      {
        output_args(tokens);
      }
    //  else if(tokens[1] == "<")
     // {
     //   //deals with input and or outpput with just one argument
     // }
     // else if(token[2] == "<")
     // {

     // }
     // else
     // {
      //  continue;
     // }
        

    //end of io redirection
//---------------------------------------------------------------------------------------
    
        //internal commands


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
    

//---------------------------------------------------------------------------------------
            //external commands

            else{
                pid_t pid = fork(); //crea child process
                int status; 
                if (pid == 0){ //child quando 0
                    if(execvp(tokens[0], tokens) == -1)
                    {
                        perror("chiild process"); //modify all error signaling to this

                    }
                    exit(1);
                }
                else if (pid < 0) //errore con fork
                {
                    perror("error while forking the process....");

                }
                else
                {
                    do{
                        waitpid(pid, &status, WUNTRACED);
                    }
                    while(!WIFEXITED(status) && !WIFSIGNALED(status));


                }
            }



           free(buffer);


        }



   }


	return 0;
}



//io rideraction friday


//programname arg1 arg2 < inputfile > outputfile
// it will execute the porgram with arguments arg1 and arg2, then instead of keyboard input the input will
//be form the inputfile and instead of displaying output on screen it will be copied to file

//should work for echo, dir,environ and help

//if simbol for output rederection is > create file if non exitend and store output, empty file if existent and store output
//if simbol is >> create file if exitent and store output, append output to other stuff in file 

//./custumshell echo < input > output

//1.open file, give it to args as input, open output file to write or create outputfile and write




//background ex saturday, sunday
//everything should work, monday

