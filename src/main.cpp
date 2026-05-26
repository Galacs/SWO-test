#include <Arduino.h>
#include <sys/unistd.h>
#include <errno.h>

void setup() {
}

extern "C" int _write(int file, char *data, int len) {
  if ((file != STDOUT_FILENO) && (file != STDERR_FILENO)) {
    errno = EBADF;
    return -1;
  }

  for (int i = 0; i < len; i++) {
    ITM_SendChar(data[i]);
  }
  return len;
}

void loop() {
  printf("salut: %d\n", HAL_RCC_GetSysClockFreq());
  delay(1000);
}
