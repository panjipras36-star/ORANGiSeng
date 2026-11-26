#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <openssl/evp.h>

#define BUFFER_SIZE 4096
#define MAX_STRINGS 30
#define MIN_STRING_LENGTH 4

// strings extraction

void extractStrings(FILE *file) {
    int ch;
    char buffer[256];
    int length = 0;
    int count = 0;

    printf("\n[+] Extracted Strings:\n");
    printf("----------------------------------\n");
    rewind(file);
    while ((ch = fgetc(file)) != EOF) {
        if (isprint(ch)) {
            if (length < 255) {
                buffer[length++] = ch;
            }
        } else {

            if (length >= MIN_STRING_LENGTH && count < MAX_STRINGS) {
                buffer[length] = '\0';
                printf("%s\n", buffer);
                count++;
            }
            length = 0;
        }
        if (count >= MAX_STRINGS) {
            break;
        }
    }

 if (length >= MIN_STRING_LENGTH && count < MAX_STRINGS) {
        buffer[length] = '\0';
        printf("%s\n", buffer);
        count++;
    }

 if (count == 0) {
        printf("No readable strings found.\n");
    }

  printf("----------------------------------\n");
    printf("[+] Total Strings Displayed: %d\n", count);

    rewind(file);
}
// SHA-256 HASHING


int calculateSHA256(FILE *file) {

    unsigned char buffer[BUFFER_SIZE];
    unsigned char hash[EVP_MAX_MD_SIZE];

    unsigned int hashLength = 0;

    EVP_MD_CTX *context = EVP_MD_CTX_new();

    if (context == NULL) {
        printf("[!] Failed to create SHA-256 context.\n");
        return 0;
    }

    if (EVP_DigestInit_ex(context, EVP_sha256(), NULL) != 1) {
        printf("[!] SHA-256 initialization failed.\n");
        EVP_MD_CTX_free(context);
        return 0;
    }

    rewind(file);

    size_t bytesRead;

while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {

if (EVP_DigestUpdate(context, buffer, bytesRead) != 1) {
     printf("[!] SHA-256 update failed.\n");
     EVP_MD_CTX_free(context);
    return 0;
        }
    }

 if (ferror(file)) {
      printf("[!] Error reading file during hashing.\n");
     EVP_MD_CTX_free(context);
     return 0;
    }

 if (EVP_DigestFinal_ex(context, hash, &hashLength) != 1) {
       printf("[!] SHA-256 finalization failed.\n");
     EVP_MD_CTX_free(context);
       return 0;
    }

    printf("\n[+] SHA-256: ");

    for (unsigned int i = 0; i < hashLength; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
    EVP_MD_CTX_free(context);
    rewind(file);
    return 1;
}
int main() {
    printf("###=======================###\n");
    printf(" ORANGiSeng v1.0\n");
    printf(" Suspicious file analyzer\n");
    printf("###=======================###\n");

    char filepath[250];
    printf("\nEnter file path: ");

if (fgets(filepath, sizeof(filepath), stdin) == NULL) {
     printf("[!] Failed to read file path.\n");
         return 1;
    }
    filepath[strcspn(filepath, "\n")] = '\0';
    if (filepath[0] == '\0') {
        printf("[!] File path cannot be empty.\n");
        return 1;
    }
    printf("\nFile path: %s\n", filepath);
    FILE *file = fopen(filepath, "rb");
    if (file == NULL) {
        printf("[!] Failed to open file.\n");
        return 1;
    }
   printf("[+] File successfully opened.\n");

    // file size

    if (fseek(file, 0, SEEK_END) != 0) {
      printf("[!] Failed to determine file size.\n");
      fclose(file);
      return 1;
    }

    long fileSize = ftell(file);

    if (fileSize < 0) {
     printf("[!] Failed to read file size.\n");
      fclose(file);
       return 1;
    }
    rewind(file);
    printf("[+] File Size: %ld bytes\n", fileSize);
    // file extension

    char *filename = strrchr(filepath, '/');

    filename = (filename != NULL) ? filename + 1 : filepath;

    char *extension = strrchr(filename, '.');

   if (extension != NULL && extension != filename) {
        printf("[+] File Extension: %s\n", extension);
    } else {
        extension = NULL;
    }
    // File signature

    unsigned char signature[8] = {0};

  size_t bytesRead = fread(signature, 1, sizeof(signature), file);

  printf("[+] Bytes Read: %zu\n", bytesRead);

 printf("[+] File Signature: ");

  for (size_t i = 0; i < bytesRead; i++) {
       printf("%02X ", signature[i]);
    }
    printf("\n");

    // file type detection
  const char *detectedType = "Unknown";
   if (bytesRead >= 4 &&
      memcmp(signature, "\x25\x50\x44\x46", 4) == 0) {

       detectedType = "PDF";
    } else if (bytesRead >= 8 &&
       memcmp(signature, "\x89\x50\x4E\x47\x0D\x0A\x1A\x0A", 8) == 0) {
      detectedType = "PNG";
    } else if (bytesRead >= 3 &&
       memcmp(signature, "\xFF\xD8\xFF", 3) == 0) {
      detectedType = "JPEG";
    } else if (bytesRead >= 4 &&
      memcmp(signature, "\x7F\x45\x4C\x46", 4) == 0) {
      detectedType = "ELF";
    } else if (bytesRead >= 4 &&
      memcmp(signature, "\x50\x4B\x03\x04", 4) == 0) {
       detectedType = "ZIP";
    }
  printf("[+] Detected File Type: %s\n", detectedType);

    // EXTENSION CHECKER
    int match = 0;

    if (extension != NULL) {

        if (strcmp(detectedType, "PDF") == 0 &&
           strcasecmp(extension, ".pdf") == 0) {

            match = 1;

        } else if (strcmp(detectedType, "PNG") == 0 &&
            strcasecmp(extension, ".png") == 0) {
            match = 1;
        } else if (strcmp(detectedType, "JPEG") == 0 &&
            (strcasecmp(extension, ".jpg") == 0 ||
             strcasecmp(extension, ".jpeg") == 0)) {
            match = 1;
        } else if (strcmp(detectedType, "ELF") == 0 &&
            strcasecmp(extension, ".elf") == 0) {

            match = 1;
        } else if (strcmp(detectedType, "ZIP") == 0 &&
            strcasecmp(extension, ".zip") == 0) {

            match = 1;
        }
      if (match) {
            printf("[+] Extension Status: MATCH\n");
        } else {
           printf("[!] Extension Status: MISMATCH\n");
        }
    } else {
        printf("[+] Extension Status: NO EXTENSION\n");
    }
    extractStrings(file);
    calculateSHA256(file);

    // CLEANUP    
    fclose(file);
    printf("\n[+] Analysis completed.\n");

    return 0;
}