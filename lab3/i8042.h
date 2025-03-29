#ifndef I8042_H
#define I8042_H

#define KBC_STATUS_REG 0x64  
#define KBC_OUT_BUF    0x60  

#define KBC_OUT_BUF_FULL   BIT(0) 
#define KBC_PARITY_ERROR   BIT(7) 
#define KBC_TIMEOUT_ERROR  BIT(6)

#endif
