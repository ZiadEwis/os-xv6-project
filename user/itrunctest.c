
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

#define BLOCK_SIZE 1024
#define TEST_BLOCKS 530

char buf[BLOCK_SIZE];

int
main(void)
{
  int fd, i;

  fd = open("empty.test", O_CREATE | O_WRONLY);
  if(fd < 0)
    exit(1);
  close(fd);

  if(unlink("empty.test") < 0){
    printf("FAIL: empty file cleanup\n");
    exit(1);
  }
  printf("PASS: empty file cleanup\n");

  
  fd = open("direct.test", O_CREATE | O_WRONLY);
  if(fd < 0)
    exit(1);

  for(i = 0; i < 10; i++){
    if(write(fd, buf, BLOCK_SIZE) != BLOCK_SIZE)
      exit(1);
  }
  close(fd);

  if(unlink("direct.test") < 0){
    printf("FAIL: direct blocks cleanup\n");
    exit(1);
  }
  printf("PASS: direct blocks cleanup\n");

  fd = open("single.test", O_CREATE | O_WRONLY);
  if(fd < 0)
    exit(1);

  for(i = 0; i < 100; i++){
    if(write(fd, buf, BLOCK_SIZE) != BLOCK_SIZE)
      exit(1);
  }
  close(fd);

  if(unlink("single.test") < 0){
    printf("FAIL: single indirect cleanup\n");
    exit(1);
  }
  printf("PASS: single indirect cleanup\n");

  
  fd = open("boundary267.test", O_CREATE | O_WRONLY);
  if(fd < 0)
    exit(1);

  for(i = 0; i < 267; i++){
    if(write(fd, buf, BLOCK_SIZE) != BLOCK_SIZE)
      exit(1);
  }
  close(fd);

  if(unlink("boundary267.test") < 0){
    printf("FAIL: 267 blocks cleanup\n");
    exit(1);
  }
  printf("PASS: 267 blocks cleanup\n");

  fd = open("boundary268.test", O_CREATE | O_WRONLY);
  if(fd < 0)
    exit(1);

  for(i = 0; i < 268; i++){
    if(write(fd, buf, BLOCK_SIZE) != BLOCK_SIZE)
      exit(1);
  }
  close(fd);

  if(unlink("boundary268.test") < 0){
    printf("FAIL: 268 blocks cleanup\n");
    exit(1);
  }
  printf("PASS: 268 blocks cleanup\n");

  
  fd = open("double.test", O_CREATE | O_WRONLY);
  if(fd < 0)
    exit(1);

  for(i = 0; i < TEST_BLOCKS; i++){
    if(write(fd, buf, BLOCK_SIZE) != BLOCK_SIZE){
      printf("FAIL: double indirect write at block %d\n", i);
      close(fd);
      unlink("double.test");
      exit(1);
    }
  }
  close(fd);

  if(unlink("double.test") < 0){
    printf("FAIL: double indirect cleanup\n");
    exit(1);
  }
  printf("PASS: double indirect cleanup\n");

  fd = open("reuse.test", O_CREATE | O_WRONLY);
  if(fd < 0)
    exit(1);

  for(i = 0; i < TEST_BLOCKS; i++){
    if(write(fd, buf, BLOCK_SIZE) != BLOCK_SIZE){
      printf("FAIL: disk space reuse at block %d\n", i);
      close(fd);
      unlink("reuse.test");
      exit(1);
    }
  }
  close(fd);

  if(unlink("reuse.test") < 0){
    printf("FAIL: disk space reuse cleanup\n");
    exit(1);
  }

  printf("PASS: disk space reuse\n");
  printf("All itrunc tests passed!\n");

  exit(0);
}
