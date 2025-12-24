
/*

I am trying to build a simple system in C that will make me track the movies, shows, games, and animes that I am interested in.
I add the "Work" to the system, and it might be one of these types (movies, shows, games, and animes), and I might see it and I might not "finished/unfinished".

So, I wanted to make some functions that will print a list of these works based on each state, movie->unfinished, game->finished and so on.
But I have figured out that this will be bad (threaten the don't repeat yourself principle). So I have to think about another idea.
I came with another solution that I make one function that will print based on some kind of flag that will change its behaviour,
but I didn't like this since the implementation of it can cause (in my opinion) some dump implementation of the polymorphism.

So it came to my mind the idea of using the power of the binary logic, the savior of a lot of optimization issues.
So with each record in the system (I use the file system by the way, no databases) there will be only the ID, title, and the binary value that will represent the state of this work (movie finished, game unfinished, ...).

I don't care about the readability, even if it feels a bit mathy, If it is optimized then let's go with it.

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FINISHED 1
#define MOVIE 2
#define SHOW 4
#define GAME 8
#define ANIME 16

char *sep = "//#//";
char *file_path = "/home/ebrahim/Desktop/Programs/datasets/n2data.txt";

int total_works = 0, movies = 0, shows = 0, animes = 0, games = 0, finished = 0;

typedef struct work
{
    int ID;
    char *title;
    int state;
} Work;

void init()
{
    FILE *f = fopen(file_path, "r");

    char record[200];
    char *tok;

    while (fgets(record, 200, f) != NULL)
    {
        tok = strtok(record, sep);

        if ((atoi(tok) & FINISHED) == FINISHED)
            finished++;

        if ((atoi(tok) & MOVIE) == MOVIE)
            movies++;

        if ((atoi(tok) & SHOW) == SHOW)
            shows++;

        if ((atoi(tok) & ANIME) == ANIME)
            animes++;

        if ((atoi(tok) & GAME) == GAME)
            games++;

        total_works++;
    }
    total_works--;
    fclose(f);
}

Work record_to_struct(char *record)
{
    Work w = {0};
    char *tok = strtok(record, "//#//");
    if (!tok)
        return w;
    w.ID = atoi(tok);

    tok = strtok(NULL, "//#//");
    if (!tok)
        return w;
    w.state = atoi(tok);

    tok = strtok(NULL, "//#//");
    if (!tok)
        return w;
    w.title = tok;

    return w;
}

void print_work(Work w)
{
    printf("\n------------------------\n");
    printf("ID        : %d\n", w.ID);
    printf("State     : %d\n", w.state);
    printf("Title     : %s", w.title);
    printf("------------------------\n");
}

void print_works(int flag)
{
    FILE *f = fopen(file_path, "r");

    char record[200];

    char *state;
    char *ID;
    char *title;

    int total = 0;

    printf("--------------------------------------------\n");
    printf("%-5s|%-51s\n", "ID", "Title");
    printf("--------------------------------------------\n");

    while (fgets(record, 200, f) != NULL)
    {
        state = strtok(record, sep);
        if ((atoi(state) & flag) == flag)
        {
            ID = strtok(NULL, sep);
            title = strtok(NULL, sep);

            printf("%-5s|%s", ID, title);
            total++;
        }
    }

    printf("--------------------------------------------\n");
    printf("Total:%d\n", total);
    printf("--------------------------------------------\n");

    fclose(f);
}

int main(void)
{
    system("clear");
    init();
    printf("-----------------------------------------------------------\n");
    printf("Total:%d Finished:%d Movies:%d Shows:%d Games:%d Animes:%d\n", total_works, finished, movies, shows, games, animes);
    printf("-----------------------------------------------------------\n");

    print_works(MOVIE);
    print_works(SHOW);
    print_works(GAME);
    print_works(ANIME);

    return 0;
}

/*Useful snippets*/
/*
    //Often needed after scanf()
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
    */

/*
//How strtok work.
char record[50] = "79//#//Movie//#//Come and see";
char *tok;
tok = strtok(record, "//#//");
printf("%s\n", tok);
tok = strtok(NULL, "//#//");
printf("%s\n", tok);
tok = strtok(NULL, "//#//");
printf("%s\n", tok);

//The below code will cause a seg fault, because "tok" will be NULL.
tok = strtok(NULL, "//#//");
printf("%s\n", tok);
*/