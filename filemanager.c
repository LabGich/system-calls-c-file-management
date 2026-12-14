
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/stat.h>

#define SIZE 1024

void listFiles() {
    DIR *dir;
    struct dirent *entry;

    dir = opendir(".");

    if (dir == NULL) {
        perror("opendir");
        return;
    }

    printf("\n--- Files in Current Directory ---\n");

    while ((entry = readdir(dir)) != NULL) {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);
}

void createFile() {
    char filename[SIZE];

    printf("Enter filename: ");
    scanf("%1023s", filename);

    int fd = open(filename, O_CREAT | O_EXCL | O_WRONLY, 0644);

    if (fd == -1) {
        perror("File creation failed");
        return;
    }

    printf("File created successfully.\n");
    close(fd);
}

void readFile() {
    char filename[SIZE];
    char buffer[SIZE];
    ssize_t bytes;

    printf("Enter filename: ");
    scanf("%1023s", filename);

    int fd = open(filename, O_RDONLY);

    if (fd == -1) {
        perror("File opening failed");
        return;
    }

    printf("\n--- File Contents ---\n");

    while ((bytes = read(fd, buffer, sizeof(buffer))) > 0) {
        write(STDOUT_FILENO, buffer, bytes);
    }

    if (bytes == -1)
        perror("Read failed");

    printf("\n");
    close(fd);
}

void writeFile() {
    char filename[SIZE];
    char content[SIZE];

    printf("Enter filename: ");
    scanf("%1023s", filename);

    int fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);

    if (fd == -1) {
        perror("File opening failed");
        return;
    }

    printf("Enter content (one line): ");
    getchar();
    fgets(content, sizeof(content), stdin);

    if (write(fd, content, strlen(content)) == -1)
        perror("Write failed");
    else
        printf("Content written successfully.\n");

    close(fd);
}

void deleteFile() {
    char filename[SIZE];

    printf("Enter filename: ");
    scanf("%1023s", filename);

    if (unlink(filename) == 0)
        printf("File deleted successfully.\n");
    else
        perror("Delete failed");
}

void copyFile() {
    char source[SIZE], destination[SIZE];
    char buffer[SIZE];
    ssize_t bytes;
    int src, dest;

    printf("Enter source filename: ");
    scanf("%1023s", source);

    printf("Enter destination filename: ");
    scanf("%1023s", destination);

    src = open(source, O_RDONLY);

    if (src == -1) {
        perror("Source opening failed");
        return;
    }

    dest = open(destination, O_WRONLY | O_CREAT | O_EXCL, 0644);

    if (dest == -1) {
        perror("Destination creation failed");
        close(src);
        return;
    }

    while ((bytes = read(src, buffer, sizeof(buffer))) > 0) {
        ssize_t offset = 0;

        while (offset < bytes) {
            ssize_t written = write(
                dest, buffer + offset, bytes - offset
            );

            if (written <= 0) {
                perror("Copy failed");
                close(src);
                close(dest);
                unlink(destination);
                return;
            }

            offset += written;
        }
    }

    if (bytes == -1) {
        perror("Read failed");
        unlink(destination);
    } else {
        printf("File copied successfully.\n");
    }

    close(src);
    close(dest);
}

int main() {
    int choice;

    while (1) {
        printf("\n===== BASIC FILE MANAGER =====\n");
        printf("1. List Files\n");
        printf("2. Create File\n");
        printf("3. Read File\n");
        printf("4. Write to File\n");
        printf("5. Delete File\n");
        printf("6. Copy File\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        switch (choice) {
            case 1:
                listFiles();
                break;

            case 2:
                createFile();
                break;

            case 3:
                readFile();
                break;

            case 4:
                writeFile();
                break;

            case 5:
                deleteFile();
                break;

            case 6:
                copyFile();
                break;

            case 7:
                printf("Exiting File Manager...\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
