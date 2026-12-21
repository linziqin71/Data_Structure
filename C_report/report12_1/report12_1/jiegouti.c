#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#define MAX_BOOKS 100
#define BOOK_FILE "books_lab12.tsv"

typedef struct {
    int id;
    char name[64];
    char category[32];
    int year;
} Book;

/* Read a whole line, rejecting rather than truncating long input. */
int read_line(char* out, size_t size) {
    int ch;
    size_t n;
    if (!fgets(out, (int)size, stdin)) return 0;
    n = strlen(out);
    if (n > 0 && out[n - 1] == '\n') {
        out[n - 1] = '\0';
    }
    else if (!feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        return 0;
    }
    return 1;
}

int read_integer(const char* prompt, int* out) {
    char buf[64], * end;
    long value;
    printf("%s", prompt);
    if (!read_line(buf, sizeof buf)) return 0;
    errno = 0;
    value = strtol(buf, &end, 10);
    if (errno == ERANGE || buf == end || value < INT_MIN ||
        value > INT_MAX || *end != '\0') return 0;
    *out = (int)value;
    return 1;
}

int read_text(const char* prompt, char* out, size_t size) {
    printf("%s", prompt);
    if (!read_line(out, size)) return 0;
    return out[0] != '\0' && strchr(out, '\t') == NULL;
}

int find_book(const Book books[], size_t count, int id) {
    for (size_t i = 0; i < count; ++i)
        if (books[i].id == id) return (int)i;
    return -1;
}

void show_books(const Book books[], size_t count) {
    printf("Total books: %zu\n", count);
    for (size_t i = 0; i < count; ++i)
        printf("%d | %s | %s | %d\n", books[i].id,
            books[i].name, books[i].category, books[i].year);
}

int save_books(const Book books[], size_t count) {
    FILE* fp = fopen(BOOK_FILE, "w");
    if (!fp) { perror("Open for writing"); return 0; }
    for (size_t i = 0; i < count; ++i) {
        if (fprintf(fp, "%d\t%s\t%s\t%d\n", books[i].id,
            books[i].name, books[i].category,
            books[i].year) < 0) {
            perror("Write"); fclose(fp); return 0;
        }
    }
    if (fclose(fp) != 0) { perror("Close"); return 0; }
    return 1;
}

int load_books(Book books[], size_t* count) {
    FILE* fp = fopen(BOOK_FILE, "r");
    Book temp[MAX_BOOKS];
    size_t used = 0;
    char line[256];
    if (!fp) { perror("Open for reading"); return 0; }
    while (fgets(line, sizeof line, fp)) {
        Book b;
        char tail;
        if (used == MAX_BOOKS ||
            sscanf(line, "%d\t%63[^\t]\t%31[^\t]\t%d %c",
                &b.id, b.name, b.category, &b.year, &tail) != 4 ||
            b.id <= 0 || b.year < 1900 || b.year > 2100 ||
            find_book(temp, used, b.id) >= 0) {
            puts("Invalid file data; keeping existing records.");
            fclose(fp);
            return 0;
        }
        temp[used++] = b;
    }
    if (ferror(fp) || fclose(fp) != 0) {
        puts("File read/close error.");
        return 0;
    }
    memcpy(books, temp, used * sizeof temp[0]);
    *count = used;
    return 1;
}

int main(void) {
    Book books[MAX_BOOKS] = {
        { 101, "C Programming", "Computer", 2021 },
        { 102, "Data Structures", "Computer", 2022 },
        { 103, "Linear Algebra", "Math", 2019 },
        { 104, "Network Basics", "Network", 2023 },
        { 105, "Cryptography", "Security", 2024 }
    };
    size_t count = 5;
    int choice, id;
    for (;;) {
        puts("\n1.Add 2.Show 3.Find 4.Save 5.Load 0.Exit");
        if (!read_integer("Choice: ", &choice)) {
            puts("Invalid input or EOF; exit.");
            break;
        }
        if (choice == 0) break;
        if (choice == 1) {
            Book b;
            if (count == MAX_BOOKS) { puts("Book list full."); continue; }
            if (!read_integer("ID: ", &b.id) || b.id <= 0 ||
                find_book(books, count, b.id) >= 0 ||
                !read_text("Name: ", b.name, sizeof b.name) ||
                !read_text("Category: ", b.category, sizeof b.category) ||
                !read_integer("Year (1900-2100): ", &b.year) ||
                b.year < 1900 || b.year > 2100) {
                puts("Invalid data or duplicate ID.");
                continue;
            }
            books[count++] = b;
            puts("Added.");
        }
        else if (choice == 2) {
            show_books(books, count);
        }
        else if (choice == 3) {
            if (!read_integer("Find ID: ", &id)) {
                puts("Invalid ID."); continue;
            }
            int pos = find_book(books, count, id);
            if (pos < 0) puts("Not found.");
            else printf("Found: %s (%d)\n", books[pos].name, books[pos].year);
        }
        else if (choice == 4) {
            puts(save_books(books, count) ? "Saved." : "Save failed.");
        }
        else if (choice == 5) {
            puts(load_books(books, &count) ? "Loaded." : "Load failed.");
        }
        else {
            puts("Invalid menu option.");
        }
    }
    return 0;
}