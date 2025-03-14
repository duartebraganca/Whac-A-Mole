#include <lcom/lcf.h>

#include <stdint.h>

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int util_sys_inb(int port, uint8_t *byte) {
    
  uint32_t temp; // sys calls return 4 byte value even if sys_inb only reads a byte (stored in LSB of temp)
  
  // error handeling
  if (byte == NULL)
    return 1;

  if (sys_inb(port, &temp) != OK)
    return 1;
  
  *byte = (uint8_t)temp; // by converting uint32_t -> uint8_t we are extracting the only important data from the sys call sys_inb (the LSB)
  return 0;
}
