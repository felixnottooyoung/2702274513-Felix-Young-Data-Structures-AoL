#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//Define sebuah struct untuk node trie
struct Node{
    char letter;
    char desc[1001];
    int endOfWord;
    struct Node *ascii[26];
}*root;

//Function untuk membuat node baru
struct Node *newNode(char ltr){
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->letter = ltr;
    strcpy(node->desc, "");
    node->endOfWord = 0;
    for(int i=0;i<26;i++){
        node->ascii[i] = NULL;
    }
    return node;
}

//Function untuk memasukkan kata ke dalam trie
void insertWord(struct Node *current, char *word, char *description){
    if(current->ascii[*word - 'a'] == NULL){
        current->ascii[*word - 'a'] = newNode(*word);
    }

    if(*word == '\0'){
        current->endOfWord = 1;
        strcpy(current->desc, description);
    }
    else{
        insertWord(current->ascii[*word - 'a'], word+1, description);
    }
}

//Function untuk mencari kata
void searchWord(struct Node *current, char *word){
    for(int i=0;i<strlen(word);i++){
        if(current->ascii[word[i] - 'a'] == NULL){
            printf("\nThere is no word \"%s\" in the dictionary!!!\n", word);
            return;
        }
        current = current->ascii[word[i] - 'a'];
    }

    if(current->endOfWord == 1){
        printf("\nSlang word : %s\n", word);
        printf("Description : %s\n", current->desc);
    }
    else{
        printf("\nThere is no word \"%s\" in the dictionary!!!\n", word);
    }
}

//Function untuk mengecek apakah trienya ada isi atau tidak
int trieIsEmpty(struct Node *current){
    int isEmpty = 1;
    for(int i=0;i<26;i++){
        if(current->ascii[i] != NULL){
            isEmpty = 0;
            break;
        }
    }
    return isEmpty;
}

//Function untuk menampilkan semua kata di dalam trie
void printAllWords(struct Node *current, char *temp, int level, int *wordCount){
    if(current->endOfWord == 1){
        temp[level] = '\0';
        printf("%d. %s\n", (*wordCount)++, temp);
    }

    for(int i=0;i<26;i++){
        if(current->ascii[i] != NULL){
            temp[level] = i + 'a';
            printAllWords(current->ascii[i], temp, level+1, wordCount);
        }
    }
}

//Function untuk menampilkan semua kata yang sesuai dengan input prefix user
void printPrefix(struct Node *current, char *prefix){
    for(int i=0;i<strlen(prefix);i++){
        if(current->ascii[prefix[i] - 'a'] == NULL){
            printf("\nThere is no prefix \"%s\" in the dictionary!!!\n", prefix);
            return;
        }
        current = current->ascii[prefix[i] - 'a'];
    }

    int wordCount = 1;
    printf("\nWords start with \"%s\" :\n", prefix);
    printAllWords(current, prefix, strlen(prefix), &wordCount);
}

//Function untuk menampilkan menu
void mainMenu(){
    printf("1. Release a new slang word\n");
    printf("2. Search a slang word\n");
    printf("3. View all slang words starting with a certain prefix word\n");
    printf("4. View all slang words\n");
    printf("5. Exit\n");
    printf("Choose (1-5) >>> ");
}

//Function untuk mengecek apakah sebuah string mengandung spasi
int containsSpace(char inputWord[]){
    int flag = 0;
    for(int i=0;i<strlen(inputWord);i++){
        if(inputWord[i] == ' '){
            flag = 1;
            break;
        }
    }
    return flag;
}

//Function untuk mengecek jumlah kata dari sebuah string
int wordCount(char inputDesc[]){
    int counter = 0;
    int spaceFlag = 1;
    for(int i=0;i<strlen(inputDesc);i++){
        if(inputDesc[i] == ' '){
            spaceFlag = 1;
        }
        else{
            if(spaceFlag == 1){
                counter++;
                spaceFlag = 0;
            }
        }
    }
    return counter;
}

int main(){
    //Declare suatu char array untuk menampung pilihan user
    char choice[101];
    //Inisialisasi root untuk menandakan awal dari trie
    root = newNode('\0');

    //Looping sampai user tersebut memilih 5, yang mana pilihan 5 berarti exit
    do{
        mainMenu();
        scanf("%[^\n]", choice);getchar();

        //Pilihan 1 untuk menambahkan slang word yang baru beserta artinya
        if(strcmp(choice, "1") == 0){
            system("cls");

            char inputWord[101];
            do{
                printf("Input a new slang word (must be more than 1 characters and contains no space) : ");
                fgets(inputWord, sizeof(inputWord), stdin);
                strlwr(inputWord);
                if(inputWord[strlen(inputWord) - 1] == '\n'){
                    inputWord[strlen(inputWord) - 1] = '\0';
                }
            }while(strlen(inputWord) <= 1 || containsSpace(inputWord) == 1);

            char inputDesc[1001];
            do{
                printf("Input a new slang word description (must be more than 2 words) : ");
                fgets(inputDesc, sizeof(inputDesc), stdin);
                strlwr(inputDesc);
                if(inputDesc[strlen(inputDesc) - 1] == '\n'){
                    inputDesc[strlen(inputDesc) - 1] = '\0';
                }
            }while(wordCount(inputDesc) <= 2);

            insertWord(root, inputWord, inputDesc);

            printf("\nPress ENTER to continue.....");getchar();
        }

        //Pilihan 2 untuk mencari slang word
        else if(strcmp(choice, "2") == 0){
            system("cls");

            char targetWord[101];
            do{
                printf("Input a slang word to be searched (must be more than 1 characters and contains no space) : ");
                fgets(targetWord, sizeof(targetWord), stdin);
                strlwr(targetWord);
                if(targetWord[strlen(targetWord) - 1] == '\n'){
                    targetWord[strlen(targetWord) - 1] = '\0';
                }
            }while(strlen(targetWord) <= 1 || containsSpace(targetWord) == 1);

            searchWord(root, targetWord);

            printf("\nPress ENTER to continue.....");getchar();
        }

        //Pilihan 3 untuk menampilkan semua slang word yang memiliki prefix sesuai dengan input user
        else if(strcmp(choice, "3") == 0){
            system("cls");

            char inputPrefix[101];
            do{
                printf("Input a prefix to be searched (must be at least 1 characters and contains no space) : ");
                fgets(inputPrefix, sizeof(inputPrefix), stdin);
                strlwr(inputPrefix);
                if(inputPrefix[strlen(inputPrefix) - 1] == '\n'){
                    inputPrefix[strlen(inputPrefix) - 1] = '\0';
                }
            }while(strlen(inputPrefix) == 0 || containsSpace(inputPrefix) == 1);

            printPrefix(root, inputPrefix);

            printf("\nPress ENTER to continue.....");getchar();
        }

        //Pilihan 4 untuk menampilkan semua slang word
        else if(strcmp(choice, "4") == 0){
            system("cls");

            if(trieIsEmpty(root) == 1){
                printf("There is no slang word yet in the dictionary!!!\n");
            }
            else{
                printf("List of all slang words in the dictionary :\n");
                char temp[101];
                int wordCount = 1;
                printAllWords(root, temp, 0, &wordCount);
            }

            printf("\nPress ENTER to continue.....");getchar();
        }

        //Jika pilihan user bukan dari 1-5, maka tampilkan pesan "invalid input"
        else if(strcmp(choice, "5") != 0){
            printf("Invalid input!!! Press ENTER to continue.....\n");getchar();
        }

        system("cls");
    }while(strcmp(choice, "5") != 0);

    //Tampilkan pesan "terima kasih dan sampai jumpa" dan menyuruh user untuk tekan ENTER untuk keluar dari program
    printf("Thank you!!! Have a nice day :)\nPress ENTER to exit.....");getchar();
    return 0;
}
