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
    unsigned char page_size_buffer[2];
    fread(page_size_buffer, sizeof(char), 2, db_file);
    unsigned short page_size = (page_size_buffer[1] | (page_size_buffer[0]<<8));
    

    // Finding the table size
    fseek(db_file, 103, SEEK_SET);
    unsigned char table_size_buffer[2];
    fread(table_size_buffer, sizeof(char), 2, db_file);
    unsigned short table_size = (table_size_buffer[1] | (table_size_buffer[0]<<8));

    printf("Database page size: %u\n", page_size);
    printf("Database table size: %u\n", table_size);
    fclose(db_file);
  }  else if(strcmp(cmd, ".tables")==0) {
    FILE *db_file = fopen(db_file_path, "rb");
    char tables[100][100];
    unsigned char table_info[6];
    fseek(db_file, 0, SEEK_END);
    long size = ftell(db_file);
    fseek(db_file, 0, SEEK_SET);
    for(long int i=0; i<size;i++) {
      fseek(db_file, i, SEEK_SET);
      fread(table_info, 1, 5, db_file);
      table_info[5] = '\0';
      if(strcmp(table_info, "table")==0){
        
        break;
      }
    }
    printf("%s - gud", table_info);
  } else {
    fprintf(stderr, "Unknown command %s\n", cmd);
    return 1;
  }

  return 0;
}
