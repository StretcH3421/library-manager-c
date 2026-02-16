#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    char name[100];
    char author[100];
    char genre[100];
    char start[11];
    char end[11];
    int score;
    char note[100];
} book;
book* library = NULL;
int bookCount = 0;
void print_help(){   
    printf("\nLIBRARY MANAGER - COMMAND LINE ARGUMENTS\n");
    printf("====================================================================================================\n");
    
    printf("  %-32s | %-15s | %-8s | %s\n", "ARGUMENT", "TYPE", "REQUIRED", "DESCRIPTION");
    printf("-----------------------------------+-----------------+----------+-----------------------------------\n");

    printf("  %s\n", "[ COMMANDS FOR ADDING A NEW BOOK |new|]");
    printf("-----------------------------------+-----------------+----------+-----------------------------------\n");

    printf("  %-32s | %-15s | %-8s | %s\n", "--name TITLE", "char*", "Yes", "Set the book title.");
    printf("  %-32s | %-15s | %-8s | %s\n", "--author NAME", "char*", "Yes", "Set the author's name.");
    printf("  %-32s | %-15s | %-8s | %s\n", "--genre GENRE", "char*", "Yes", "Set the book genre.");
    printf("  %-32s | %-15s | %-8s | %s\n", "--start DATE", "char* (ISO)", "Yes", "Set start date (ISO 8601).");
    printf("  %-32s | %-15s | %-8s | %s\n", "--end DATE", "char* (ISO)", "No", "Set finish date (ISO 8601).");
    printf("  %-32s | %-15s | %-8s | %s\n", "--score RATING", "int", "No", "Set rating (1-5, 5 is best).");
    printf("  %-32s | %-15s | %-8s | %s\n", "--note TEXT", "char*", "No", "Set an additional note.");
 
    printf("                                   |                 |          |\n");

    printf("-----------------------------------+-----------------+----------+-----------------------------------\n");
    printf("  %s\n", "[ COMMANDS FOR LISTING & FILTERING |list| ]");
    printf("-----------------------------------+-----------------+----------+-----------------------------------\n");
    
    printf("  %-32s | %-15s | %-8s | %s\n", "--genre GENRE", "char*", "No", "Show only books of this genre.");
    printf("  %-32s | %-15s | %-8s | %s\n", "--reading", "flag", "No", "Show books currently reading.");
    printf("  %-32s | %-15s | %-8s | %s\n", "--completed", "flag", "No", "Show books that are finished.");
    printf("  %-32s | %-15s | %-8s | %s\n", "--score RATING", "int", "No", "Show books with score >= input.");

    printf("====================================================================================================\n\n");
}

int isDate(char* text){
   if(strlen(text)!=10){
    return 1;
    }else if(text[4]!='-' || text[7]!='-'){
        return 1;
        }else return 0;  
}

int newFile(book a){
   
   FILE *file = fopen("reading_journal.txt","a");
   
   if(file == NULL){
      printf("subor sa nepodarilo otvorit");
      return 1;
   } 

   fprintf(file,"%s|%s|%s|%s|%s|%d|%s\n",a.name,a.author,a.genre,a.start,a.end,a.score,a.note);
   fclose(file);
   printf("uspesne pridana kniha");
   return 0;
}
int newBook(int argc, char* argv[]){
    if(argc<=2){
        printf("chybajuce argumenty, 'journal --help' pre pomoc");
        return 1;
    }
    book newRow = {0};

    bool nameBool = false;
    bool authorBool = false;
    bool genreBool = false;
    bool startBool = false;
    bool endBool = false;
    bool scoreBool = false;
    bool noteBool = false;
    
   for(int i=2;i<argc;i++){
        if (strcmp(argv[i],"--name") == 0){
           if(i + 1 < argc && argv[i+1][0] !='-'){
            char* name = argv[i+1];
             nameBool = true;
             strcpy(newRow.name, name);
           }else{
            printf("chyba v argumente --name, './journal --help' pre pomoc");
             return 1;
           }
        }
        if (strcmp(argv[i],"--author") == 0){
           if(i + 1 < argc && argv[i+1][0] !='-'){
            char* author = argv[i+1];
             authorBool = true;
             strcpy(newRow.author, author);
           }else{
            printf("chyba v argumente --author, './journal --help' pre pomoc");
             return 1;
           }
        }
        if (strcmp(argv[i],"--genre") == 0){
           if(i + 1 < argc && argv[i+1][0] !='-'){
            char* genre = argv[i+1]; 
             genreBool = true;
             strcpy(newRow.genre, genre);
           }else{
            printf("chyba v argumente --genre, './journal --help' pre pomoc");
             return 1;
           }
        }
        if (strcmp(argv[i],"--start") == 0){
           if(i + 1 < argc && argv[i+1][0] !='-'){
            char* start = argv[i+1];
             if(isDate(start)==1){
              printf("chyba v syntaxe datumu XXXX-XX-XX");
               return 1;
                }
                startBool = true;
                strcpy(newRow.start, start);
           }else{
            printf("chyba v argumente --start, './journal --help' pre pomoc");
             return 1;
           }
        }
        if (strcmp(argv[i],"--end") == 0){
           if(i + 1 < argc && argv[i+1][0] !='-'){
            char* end = argv[i+1];
             if(isDate(end)==1){
              printf("chyba v syntaxe datumu XXXX-XX-XX");
               return 1;
                }
                endBool = true;
                strcpy(newRow.end, end);
           }else{
            printf("chyba v argumente --end, './journal --help' pre pomoc");
             return 1;
           }
        }if (strcmp(argv[i],"--score") == 0){
           if(i + 1 < argc && argv[i+1][0] !='-'){
            int score = atoi(argv[i+1]);
                if(score<1||score>5){
                    printf("score musi by medzi 1-5");
                    return 1;    
                }
             scoreBool = true;
             newRow.score = score;
           }else{
            printf("chyba v argumente --score, './journal --help' pre pomoc");
             return 1;
           }
        }if (strcmp(argv[i],"--note") == 0){
           if(i + 1 < argc && argv[i+1][0] !='-'){
            char* note = argv[i+1];
             noteBool = true;
             strcpy(newRow.note, note);
           }else{
            printf("chyba v argumente --note, './journal --help' pre pomoc");
             return 1;
           }
        }

    }
    if(!nameBool||!authorBool||!genreBool||!startBool){
      printf("missing mandatory argument, check --help");
      return 1;
    }
    newFile(newRow);
    return 0;
}
int loadLibrary(){
FILE *file = fopen("reading_journal.txt","r");

char text[1000];

if(file == NULL){    
   printf("subor sa nepodarilo otvorit");
   return 1;
}
while(fgets(text,1000,file)!=NULL){
   
   book* temp = realloc(library,(bookCount+1)*sizeof(book));
   if(temp == NULL){
      printf("Chyba pamate");
      free(library);
      fclose(file);
      return 1;
   }
 library = temp;

char* line;
char* cursor = text;
 text[strcspn(text,"\n")] = 0;

 line = strchr(cursor, '|');
 if(line!=NULL){
   *line = '\0';
 }
strcpy(library[bookCount].name,cursor);
cursor = line + 1;

line = strchr(cursor, '|');
if(line!=NULL){
   *line = '\0';
}
strcpy(library[bookCount].author,cursor);
cursor = line + 1;

line = strchr(cursor, '|');
if(line!=NULL){
   *line = '\0';
}
strcpy(library[bookCount].genre,cursor);
cursor = line + 1;

line = strchr(cursor, '|');
 if(line!=NULL){
   *line = '\0';
 }
strcpy(library[bookCount].start,cursor);
cursor = line + 1;

line = strchr(cursor, '|');
 if(line!=NULL){
   *line = '\0';
 }
strcpy(library[bookCount].end,cursor);
cursor = line + 1;

line = strchr(cursor, '|');
if(line!=NULL){
   *line = '\0';
}
library[bookCount].score = atoi(cursor);
if(line) cursor = line + 1;

strcpy(library[bookCount].note,cursor);

bookCount++;
}
fclose(file);
return 0;
}
int listBook(int argc,char* argv[]){
   if(bookCount == 0){
      printf("kniznica je prazdna");
      return 1;
   }
   if(argc > 4){
      printf("moc vela argumentov, 'journal --help'");
      return 1;
   }
   if(argc == 2 && strcmp(argv[1],"list")==0){
      for(int i=0;i<bookCount;i++){
       printf("KNIHA_CISLO[%d]\n",i+1);
       printf("Meno: %s\n",library[i].name);
       printf("Autor: %s\n",library[i].author);
       printf("Zaner: %s\n",library[i].genre);
       printf("Start: %s\n",library[i].start);
       printf("Koniec: %s\n",library[i].end);
       printf("Hodnotenie: %d/5\n",library[i].score);
       printf("Poznamka: %s\n",library[i].note);
       printf("---------------------------------\n");
      }
      return 0;
   }
   if(argc>=4&&strcmp(argv[2],"--genre")==0){
      char* genreText = argv[3];
      for(int i=0;i<bookCount;i++){
         if(strcmp(library[i].genre,genreText)==0){
            printf("KNIHA_CISLO[%d]\n",i+1);
            printf("Meno: %s\n",library[i].name);
            printf("Autor: %s\n",library[i].author);
            printf("Zaner: %s\n",library[i].genre);
            printf("Start: %s\n",library[i].start);
            printf("Koniec: %s\n",library[i].end);
            printf("Hodnotenie: %d/5\n",library[i].score);
            printf("Poznamka: %s\n",library[i].note);
            printf("---------------------------------\n");
         }
      }
      return 0;
   }
   if(argc<=3&&strcmp(argv[2],"--reading")==0){
      for(int i=0;i<bookCount;i++){
         if(strlen(library[i].end)!=10){
            printf("KNIHA_CISLO[%d]\n",i+1);
            printf("Meno: %s\n",library[i].name);
            printf("Autor: %s\n",library[i].author);
            printf("Zaner: %s\n",library[i].genre);
            printf("Start: %s\n",library[i].start);
            printf("Koniec: %s\n",library[i].end);
            printf("Hodnotenie: %d/5\n",library[i].score);
            printf("Poznamka: %s\n",library[i].note);
            printf("---------------------------------\n");
         }
      }
      return 0;
   }
   if(argc<=3&&strcmp(argv[2],"--completed")==0){
      for(int i=0;i<bookCount;i++){
         if(strlen(library[i].end)==10){
            printf("KNIHA_CISLO[%d]\n",i+1);
            printf("Meno: %s\n",library[i].name);
            printf("Autor: %s\n",library[i].author);
            printf("Zaner: %s\n",library[i].genre);
            printf("Start: %s\n",library[i].start);
            printf("Koniec: %s\n",library[i].end);
            printf("Hodnotenie: %d/5\n",library[i].score);
            printf("Poznamka: %s\n",library[i].note);
            printf("---------------------------------\n");
         }
      }
      return 0;
   }
   if(argc<=4&&strcmp(argv[2],"--score")==0){
      int scoreText = atoi(argv[3]);
      if(scoreText < 1 || scoreText > 5){printf("score musi byt cislo od 1 do 5,'journal --help'");return 1;}
      for(int i=0;i<bookCount;i++){
         if(library[i].score >= scoreText){
            printf("KNIHA_CISLO[%d]\n",i+1);
            printf("Meno: %s\n",library[i].name);
            printf("Autor: %s\n",library[i].author);
            printf("Zaner: %s\n",library[i].genre);
            printf("Start: %s\n",library[i].start);
            printf("Koniec: %s\n",library[i].end);
            printf("Hodnotenie: %d/5\n",library[i].score);
            printf("Poznamka: %s\n",library[i].note);
            printf("---------------------------------\n");
         }
      }
      return 0;
   }
   printf("chyba programu, 'journal --help'");
return 1;
}
int main(int argc, char* argv[]){
   
   FILE *file = fopen("reading_journal.txt","r");
   if(file != NULL){
      fclose(file);
    }
   if(file == NULL){
   FILE *file = fopen("reading_journal.txt","w");
   fclose(file);
    }
   

  loadLibrary();
   if(argc == 1){
            print_help();
            return 0;
        }

    if(strcmp(argv[1], "--help") == 0) {
            print_help();
         }
         else if(strcmp(argv[1],"new") == 0){
            newBook(argc,argv);
         } 
         else if(strcmp(argv[1],"list") == 0){
            listBook(argc,argv);
         } 
         else{
            print_help();
         }
     return 0;
}