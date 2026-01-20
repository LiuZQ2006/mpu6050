#ifndef __MPU6050_H
#define __MPU6050_H
#include "stdint.h"
#include   "MPU6050_Reg.h"
void MPU_W_SCL(uint8_t x);
void MPU_W_SDA(uint8_t x);
void MPU_I2C_Init(void);
uint8_t MPU_R_SDA(void);
uint8_t MPU_R_SCL(void);
void MPU_Start(void);
void MPU_Stop(void);
void MPU_SendByte(uint8_t byte);
uint8_t MPU_ReceiveByte(void);
void MPU_Send_ACK(uint8_t byte);
uint8_t MPU_ReceiveACK(void);
void MPU_WriteReg(uint8_t addres,uint8_t data);
void MPU_WriteReg_Multi(uint8_t addres,uint8_t data[],uint8_t n);
uint8_t MPU_ReadReg(uint8_t addres);
void MPU_ReadReg_Multi(uint8_t addres,uint8_t data[],uint8_t n);
void MPU_Init();
void MPU6050_GetDate(angle *obj);
void MPU6050_GetDate_PIN(uint16_t *ACCX,uint16_t *ACCY,uint16_t *ACCZ,uint16_t *GYROX,uint16_t *GYROY,uint16_t *GYROZ);
#endif