#include <stdio.h>
#include <strings.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
#define clrscr() printf("\e[1;1H\e[J")

void ex() {
	clrscr();
	printf("Thanks for playing!\n");
	return;
}

void winScreen(char st[10][10]) {
	clrscr();
	
	int i, j;
	
	for (i = 0; i < 10; i++) {
		for (j = 0; j < 10; j++) {
			printf("%c", st[i][j]);
		}
		printf("\n");
	}
	
	printf("\nCongrats, you just won!\n\n\n");
	printf("Press any key to continue...");
	getch();
	return;
}

bool inArray(char c, char arr[], int size) {
	int i;
	for (i = 0; i < size; i++) {
		if(arr[i] == c) {
			return true;
		}
	}
	return false;
}

int pause() {
	char key;
	int opt = 1;
	while(true) {
		clrscr();
		printf("+==================+\n");
		printf("|                  |\n");
		printf("|   PAUSE SCREEN   |\n");
		printf("|                  |\n");
		printf("+==================+\n\n");
		printf("[1] Continue the game ");
		
		if (opt == 1) {
			printf("<<\n");
		} else {
			printf("\n");
		}
		
		printf("[2] Exit the game ");
		
		if (opt == 2) {
			printf("<<\n");
		} else {
			printf("\n");
		}
		
		key = getch();
		
		if (key == '\r') {
			if (opt == 1) {
				return 1;
			} else {
				return 0;
			}
		} else if (key == 'w') {
			if (opt > 1) {
				opt--;
			}
		} else if (key == 's') {
			if (opt < 2) {
				opt++;
			}
		}
	}

}

void game() {
	
	srand(time(NULL));
	
	FILE *flptr;
	flptr = fopen("wordlist.txt", "r");
	
	int m = 0;
	
	char wordlist[5000][30];
	
	while (!(feof(flptr))) {
		fgets(wordlist[m], sizeof(wordlist[m]), flptr);
		wordlist[m][strlen(wordlist[m])-1] = '\0';
		m++;
	}
	
	fclose(flptr);
	
	int rdint = rand() % 5000;
	
//	char correct[100] = wordlist[rdint];
	
	//state 0
	char baseHangman[10][11] = {
		" +--------",
		" |    |   ",
		" |        ",
		" |        ",
		" |        ",
		" |        ",
		" |        ",
		" |        ",
		" |        ",
		"-=====-   "};
	
	//state 1
	char head[10][11] = {
		" +--------",
		" |    |   ",
		" |   +-+  ",
		" |   +-+  ",
		" |        ",
		" |        ",
		" |        ",
		" |        ",
		" |        ",
		"-=====-   "};
	
	//state 2
	char body[10][11] = {
		" +--------",
		" |    |   ",
		" |   +-+  ",
		" |   +-+  ",
		" |   | |  ",
		" |   +-+  ",
		" |        ",
		" |        ",
		" |        ",
		"-=====-   "};
	
	//state 3
	char LH[10][11] = {
		" +--------",
		" |    |   ",
		" |   +-+  ",
		" |  ++-+  ",
		" |  || |  ",
		" |   +-+  ",
		" |        ",
		" |        ",
		" |        ",
		"-=====-   "};
	
	//state 4
	char RH[10][11] = {
		" +--------",
		" |    |   ",
		" |   +-+  ",
		" |  ++-++ ",
		" |  || || ",
		" |   +-+  ",
		" |        ",
		" |        ",
		" |        ",
		"-=====-   "};
	
	//state 5
	char LL[10][11] = {
		" +--------",
		" |    |   ",
		" |   +-+  ",
		" |  ++-++ ",
		" |  || || ",
		" |   +-+  ",
		" |   ||   ",
		" |   =    ",
		" |        ",
		"-=====-   "};
		
	//state 6
	char RL[10][11] = {
		" +--------",
		" |    |   ",
		" |   +-+  ",
		" |  ++-++ ",
		" |  || || ",
		" |   +-+  ",
		" |   |||  ",
		" |   = =  ",
		" |        ",
		"-=====-   "};
		
	int lives = 6;
	int i, j, k, l, score = 0;
	
	char attempts[6], selected, temp, answer[strlen(wordlist[rdint])+1];
	
	for (i = 0; i < strlen(wordlist[rdint]); i++) {
		answer[i] = '_';
	}
	answer[strlen(wordlist[rdint])] = '\0';
	
	while (lives > 0) {
		clrscr();
		
		if (strcmp(answer, wordlist[rdint]) == 0) {
			for (i = 0; i < 6; i++) {
				attempts[i] = '\0';
			}
			score++;
			rdint = rand() % 5000;
			for (i = 0; i < strlen(wordlist[rdint]); i++) {
				answer[i] = '_';
			}
			answer[strlen(wordlist[rdint])] = '\0';
			lives = 6;
		}
		
		for (i = 0; i < 10; i++) {
			for (j = 0; j < 11; j++) {
				if (lives == 5) {
					for (k = 0; k < 10; k++) {
						for (l = 0; l < 10; l++) {
							baseHangman[k][l] = head[k][l];
						}
					}
				} else if (lives == 4) {
					for (k = 0; k < 10; k++) {
						for (l = 0; l < 10; l++) {
							baseHangman[k][l] = body[k][l];
						}
					}
				} else if (lives == 3) {
					for (k = 0; k < 10; k++) {
						for (l = 0; l < 10; l++) {
							baseHangman[k][l] = LH[k][l];
						}
					}
				} else if (lives == 2) {
					for (k = 0; k < 10; k++) {
						for (l = 0; l < 10; l++) {
							baseHangman[k][l] = RH[k][l];
						}
					}
				} else if (lives == 1) {
					for (k = 0; k < 10; k++) {
						for (l = 0; l < 10; l++) {
							baseHangman[k][l] = LL[k][l];
						}
					}
				} else if (lives == 0) {
					for (k = 0; k < 10; k++) {
						for (l = 0; l < 10; l++) {
							baseHangman[k][l] = RL[k][l];
						}
					}
				} 
				printf("%c", baseHangman[i][j]);
			}
			printf("\n");
		}
		printf("\n");
		printf("Score: %d\n", score);
		printf("Attempted Letters: ");
		if (strlen(attempts) > 0) {
			for (i = 0; i < strlen(attempts); i++) {
				if (i == 0) {
					printf("%c", attempts[i]);
				}
				else {
					printf(", %c", attempts[i]);
				}
			}
		}
		printf("\n\nAnswers: ");
		for (i = 0; i < strlen(answer); i++) {
			printf("%c", answer[i]);
		}
		printf("\nSelected Char: %c\n", selected);
		
		selected = getch();
		if (selected == '\r') {
			if (!(inArray(temp, wordlist[rdint], strlen(wordlist[rdint])))) {
				attempts[6-lives] = temp;
				lives--;
			} else {
				for (i = 0; i<strlen(wordlist[rdint]); i++) {
					if (temp == wordlist[rdint][i]) {
						answer[i] = temp;
					}
				}
			}
		} 
		else if (selected == 27) {
			int stat = pause();
			if (stat == 0) {
				clrscr();
				printf("===Game Over===\n\n");
				printf("Press any key to continue...");
				getch();
				for (i = 0; i < 6; i++) {
					attempts[i] = '\0';
				}
				return;
			}
		}
		else {
			temp = selected;
		}
	}
	
	clrscr();
	
	for (i = 0; i < 10; i++) {
		for (j = 0; j < 10; j++) {
			printf("%c", RL[i][j]);
		}
		printf("\n");
	}
	printf("\nYou Lost!\n");
	printf("The correct word is: %s\n\n", wordlist[rdint]);
	printf("Press any key to continue...");
	getch();
	
	for (i = 0; i < 6; i++) {
		attempts[i] = '\0';
	}
	
	return;
	
}

void mainmenu() {

	char key;
	int opt = 1;
	
	while (opt == opt) {
		
		clrscr();
		printf("=== HangmanEV ===\n");
		printf("[1] Play ");
		if (opt == 1) {
			printf("<<\n");
		} else printf("\n");
		
		printf("[2] Exit ");
		if (opt == 2) {
			printf("<<\n");
		} else printf("\n");
		
		key = getch();
		
		if (key == 'w') {
			if (opt > 1){
				opt--;
			}
		}
		else if (key == 's') {
			if (opt < 2) {
				opt++;
			}
		}
		else if (key == '\r') {
			if (opt == 1) {
				game();
			}
			else if (opt == 2) {
				break;
			}
		}
		
	}
	
	return;

}

int main() {
	
	mainmenu();
	
	ex();
	
	return 0;
	
}
