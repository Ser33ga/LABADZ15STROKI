#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define MAX_LEN 256
#define MAX_WORD_LEN 3

int count_short_words(const char *str, int max_len);

int main(void) {
	char str[MAX_LEN];
	int count;

	system("chcp 1251 > nul");
	setlocale(LC_CTYPE, "RUS");

	printf("Программа подсчета слов длиной не более %d букв\n\n", MAX_WORD_LEN);

	printf("Введите предложение: ");
	if (fgets(str, MAX_LEN, stdin) == NULL) {
		printf("Ошибка ввода строки.\n");
		return 1;
	}

	str[strcspn(str, "\r\n")] = '\0';

	if (str[0] == '\0') {
		printf("Введена пустая строка.\n");
		return 0;
	}

	count = count_short_words(str, MAX_WORD_LEN);

	printf("\nВведенное предложение: %s\n", str);
	printf("Количество слов длиной не более %d букв: %d\n", MAX_WORD_LEN, count);

	return 0;
}

int count_short_words(const char *str, int max_len) {
	int i;
	int word_len;
	int count;

	word_len = 0;
	count = 0;

	for (i = 0; str[i] != '\0'; i++) {
		if (isalpha((unsigned char)str[i])) {
			word_len++;
		}
		else {
			if (word_len > 0 && word_len <= max_len) {
				count++;
			}
			word_len = 0;
		}
	}

	if (word_len > 0 && word_len <= max_len) {
		count++;
	}

	return count;
}
