#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Budget {
    int budget;
    int year;
    char* title;
    char* titletype;
    char* top250;
};

struct Name {
    char** genre;
    char* title;
    char** directors;
    char* mustsee;
    double rating;
    double score;
    char* url;
};

struct Budget *budgetArray;
struct Name *nameArray;
int numMovies = 0;

void dosyaOkuma(const char *filename); //1
void diziBudget(); //2
void diziName(); //3
void diziGenre();  //4
void yilFilm(); //5
void scoreFilm(); //6
void icerikFilm();  //7
void genreFreq(); //8
void cleanUp(); //9

int main(int argc, char *argv[]) {
    if (argc < 2) {
    printf("Usage: .\\program_name file_name.txt\n");  //cmd ile exe dosyasıyla text dosyasını gir
    return 1;
    }
    const char *filename = argv[1];
    dosyaOkuma(filename);
    int sec;
    do {
        printf("******************************** \n");
        printf("1. Budget Listesi\n");
        printf("2. Isim Listesi\n");
        printf("3. Tur Listesi\n");
        printf("4. Yillara Gore Film Listesi\n");
        printf("5. Scorea Gore Film Listesi\n");
        printf("6. Film Icerigi\n");
        printf("7. Frequency of Genres\n");
        printf("8. Cikis\n");
        printf("1-8 arasinda sayi girin: ");
        scanf("%d", &sec);

        switch (sec) {
            case 1:
                diziBudget();
                break;
            case 2:
                diziName();
                break;
            case 3:
                diziGenre();
                break;
            case 4:
                yilFilm();
                break;
            case 5:
                scoreFilm();
                break;
            case 6:
                printf("Film adini gir:");
                char filmAd[50];
                fgets(filmAd, sizeof(filmAd), stdin);
                size_t len = strlen(filmAd);
                if (len > 0 && filmAd[len-1] == '\n') {
                    filmAd[len-1] = '\0';
                }
                icerikFilm(filmAd);
                break;
            case 7:
                genreFreq();
                break;
            case 8:
                cleanUp();
                printf("Programdan cikis yapildi.\n");
                break;
            default:
                printf("Gecersiz islem. Tekrar deneyin. \n");
                break;
        }
    } while (sec != 8);

    return 0;
}

void dosyaOkuma(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Dosya acma hatasi: %s\n", filename);
        exit(1);
    }

    char line[250];
    fgets(line, sizeof(line), file);
    while (fgets(line, sizeof(line), file)) {
        struct Budget budget;
        struct Name name;
        char *token = strtok(line, ";");

        budget.budget = atoi(token);
        token = strtok(NULL, ";");

        budget.title = strdup(token);
        name.title = strdup(token);
        token = strtok(NULL, ";");

        budget.titletype = strdup(token);
        token = strtok(NULL, ";");

        name.directors = malloc(20 * sizeof(char *));
        int directorCount  = 0;

        char* directorToken = token;
        while (*directorToken != '\0' && directorCount  < 20)
        {
            if (*directorToken == ',')
            {
                *directorToken = '\0';
                name.directors[directorCount] = strdup(token);
                directorCount++;
                token = directorToken + 1;
            }
            directorToken++;
        }
        name.directors[directorCount] = strdup(token);
        directorCount++;

        for (int i = directorCount ; i < 20; i++)
        {
            name.directors[i] = NULL;
        }
        token = strtok(NULL, ";");

        name.rating = atof(token);
        token = strtok(NULL, ";");

        token = strtok(NULL, ";");
        budget.year = atoi(token);
        token = strtok(NULL, ";");

        name.genre = malloc(20 * sizeof(char *));
        int genreCount = 0;
        char* genreToken = token;
        while (*genreToken != '\0' && genreCount < 20)
        {
            if (*genreToken == ',')
            {
                *genreToken = '\0';
                name.genre[genreCount] = strdup(token);
                genreCount++;
                token = genreToken + 1;
            }
            genreToken++;
        }
        name.genre[genreCount] = strdup(token);
        genreCount++;

        for (int i = genreCount; i < 20; i++)
        {
            name.genre[i] = NULL;
        }
        token = strtok(NULL, ";");
        name.score = atof(token);
        token = strtok(NULL, ";");

        budget.top250 = strdup(token);
        token = strtok(NULL, ";");

        name.mustsee = strdup(token);
        token = strtok(NULL, ";");

        name.url = strdup(token);

        numMovies++;
        budgetArray = realloc(budgetArray, numMovies * sizeof(struct Budget));
        nameArray = realloc(nameArray, numMovies * sizeof(struct Name));

        int i;
        for (i = numMovies - 1; i >= 0; i--)
        {
            if (i > 0 &&
            (budget.year > budgetArray[i - 1].year || (budget.year == budgetArray[i - 1].year && budget.budget > budgetArray[i - 1].budget)))
            {
                budgetArray[i] = budgetArray[i - 1];
                nameArray[i] = nameArray[i - 1];
            }
            else
            {
                budgetArray[i] = budget;
                nameArray[i] = name;
                break;
            }
        }
    }
    fclose(file);
}

void diziBudget() {
    
    printf("\nBudget Dizisi:\n");
    for (int i = 0; i < numMovies; i++) {
        struct Budget budget = budgetArray[i];
        printf("Isim: %s\t", budget.title);
        printf("Yil: %d\t", budget.year);
        printf("Butce: %d\t", budget.budget);
        printf("Title Turu: %s\t", budget.titletype);
        printf("Top 250: %s\t", budget.top250);
        printf("**********************\n");
        
    }
}

void diziName() {

    printf("\nIsim Dizisi:\n");
    for (int i = 0; i < numMovies; i++) {
        struct Name name = nameArray[i];
        printf("Isim: %s\n", name.title);
        printf("Yonetmenler: ");
        int j = 0;
        while (name.directors[j] != NULL)
        {
            printf("%s", name.directors[j]);
            if (name.directors[j + 1] != NULL) printf(", ");
            j++;
        }
        printf("\n\n\n");
        printf("Tur: %s\t", name.genre[0]);
        printf("Rating: %.1f\t", name.rating);
        printf("Score: %.1f\t", name.score);
        printf("**********************\n");
        
    }
}

void diziGenre() {
    printf("\nTurler:\n");
    char **genreSet = malloc(20 * sizeof(char *));
    int genreCount = 0;

    for (int i = 0; i < numMovies; i++)
    {
        struct Name name = nameArray[i];

        for (int j = 0; name.genre[j] != NULL; j++)
        {
            int found = 0;
            for (int k = 0; k < genreCount; k++)
            {
                if (strcmp(name.genre[j], genreSet[k]) == 0)
                {
                    found = 1;
                    break;
                }
            }
            if (!found)
            {
                genreSet[genreCount] = strdup(name.genre[j]);
                genreCount++;
            }
        }
    }
    for (int i = 0; i < genreCount; i++)
    {
        printf("%s\n", genreSet[i]);
    }
    for (int i = 0; i < genreCount; i++)
    {
        free(genreSet[i]);
    }
    free(genreSet);
}

void yilFilm() {

    printf("\nYillara Gore Filmler:\n");
    for (int i = 0; i < numMovies; i++) {
        struct Budget budget = budgetArray[i];
        printf("Yil: %d\t", budget.year);
        printf("Isim: %s\t", budget.title);
        printf("**********************\n");
        
    }
}

void scoreFilm() {
    printf("\nScorea Gore Filmler:\n");
    for (int i = 0; i < numMovies - 1; i++)
    {
        for (int j = i + 1; j < numMovies; j++)
        {
            if (nameArray[j].score > nameArray[i].score)
            {
                struct Budget tempBudget = budgetArray[i];
                budgetArray[i] = budgetArray[j];
                budgetArray[j] = tempBudget;

                struct Name tempName = nameArray[i];
                nameArray[i] = nameArray[j];
                nameArray[j] = tempName;
            }
        }
    }
    for (int i = 0; i < numMovies; i++)
    {
        struct Name name = nameArray[i];
        printf("Isim: %s\t", name.title);
        printf("Score: %.1f\t", name.score);
        printf("URL: %s", name.url);
        printf("**********************\n");
    }
    
}
void icerikFilm(const char *filmAd) {
    int found = 0;
    for (int i = 0; i < numMovies; i++)
    {
        struct Budget budget = budgetArray[i];
        struct Name name = nameArray[i];

        if (strcmp(name.title, filmAd) == 0)
        {
            found = 1;
            printf("Isim: %s\t", budget.title);
            printf("Yil: %d\t", budget.year);
            printf("Butce: %d\t", budget.budget);
            printf("Isim Turu: %s\t", budget.titletype);
            printf("Top 250: %s\t", budget.top250);
            printf("Yonetmenler: %s\t", name.directors[0]);
            printf("Tur: %s\t", name.genre[0]);
            printf("Rating: %.1f\t", name.rating);
            printf("Score: %.1f\t", name.score);
            printf("**********************\n");
            break;
        }
    }
    if (!found)
    {
        printf("Film bulunamadi. \n");
    }
}

void genreFreq() {
    printf("\nGenre Frequency:\n");
    int totalGenre = 0;

    char **genreSet = malloc(1000 * sizeof(char *));
    int genreCount = 0;

    for (int i = 0; i < numMovies; i++)
    {
        struct Name name = nameArray[i];

        for (int j = 0; name.genre[j] != NULL; j++)
        {
            totalGenre++;
            int found = 0;
            for (int k = 0; k < genreCount; k++)
            {
                if (strcmp(name.genre[j], genreSet[k]) == 0)
                {
                    found = 1;
                    break;
                }
            }
            if (!found)
            {
                genreSet[genreCount] = strdup(name.genre[j]);
                genreCount++;
            }
        }
    }

    for (int i = 0; i < genreCount; i++)
    {
        int currGenreCount = 0;
        char currGenre[50];
        strcpy(currGenre, genreSet[i]);
        for (int j = 0; j < numMovies; j++)
        {
            struct Name name = nameArray[j];
            char realGenre[26];
            for (int k = 0; name.genre[k] != NULL; k++)
            {
                strcpy(realGenre, name.genre[k]);
                if(!strcmp(currGenre, realGenre)){
                    currGenreCount++;
                }
            }
        }
        float frequency = (float)currGenreCount / totalGenre * 100;
        printf("%s: %.2f%%\n", genreSet[i], frequency);
    }

    for (int i = 0; i < genreCount; i++)
    {
        free(genreSet[i]);
    }
    free(genreSet);}

void cleanUp() {
    for (int i = 0; i < numMovies; i++)
    {
        struct Budget budget = budgetArray[i];
        struct Name name = nameArray[i];

        free(budget.title);
        free(budget.titletype);
        free(budget.top250);

        free(name.title);
        free(name.mustsee);
        free(name.url);
        int j;
        for (j = 0; j < 1; j++) {
            free(name.directors[j]);
        }
        free(name.directors);

        for (j = 0; j < 1; j++) {
            free(name.genre[j]);
        }
        free(name.genre);
    }

    free(budgetArray);
    free(nameArray);
    
}


