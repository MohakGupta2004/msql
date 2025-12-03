#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int main(int argc, char *argv[]){
  //usage of the application if the user type it incorrectly
  if (argc!=3) {
    fprintf(stderr, "Usage: msql <database path> <command>\n");
    // stderr => 2
    // stdin => 0
    // stdout => 1
    return 1;
  }
  // msql users.db .dbinfo 
  const char *db_file_path = argv[1];
  const char *cmd = argv[2];

  // in strings comparison 0 means true
  if(strcmp(cmd, ".dbinfo")==0) {
    FILE *db_file = fopen(db_file_path, "rb");
    if(!db_file) {
      fprintf(stderr, "Failed to open the database\n");
      return 1;
    }
    

    // In sqlite3 there is a header in the sql db files which is called the
    // magic sentence "SQLite format 3" as it is 16 characters and as each
    // character stores 1 byte we're moving 16 bytes.
    fseek(db_file, 16, SEEK_SET);

    // After the magic sentence two hex codes are indicates the side of the 
    // db file. Like 0x10 0x00 which refers to the 4096 bytes. That's why
    // We are calculating with 2 buffers.
    unsigned char buffer[2];
    fread(buffer, sizeof(char), 2, db_file);
    unsigned short page_size = (buffer[1] | (buffer[0]<<8));

    printf("Database page size: %u", page_size);
    fclose(db_file);
  } else {
    fprintf(stderr, "Unknown command %s\n", command);
    return 1;
  }

  return 0;
}
