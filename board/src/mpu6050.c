#include "main.h"
#include   "MPU6050_Reg.h"
void MPU_W_SCL(uint8_t x)
{
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, (GPIO_PinState)(x));  //时间
}  	  
void MPU_W_SDA(uint8_t x)
{
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, (GPIO_PinState)(x));  //数据
}  
void MPU_I2C_Init(void)
{
	MPU_W_SCL(1);
	MPU_W_SDA(1);
}
uint8_t MPU_R_SDA(void)
{
	uint8_t value;
	value=HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_11);
	HAL_Delay(10);
	return value;
}
uint8_t MPU_R_SCL(void)
{
	uint8_t value;
	value=HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_10);
	HAL_Delay(10);
	return value;
}
void MPU_Start(void)
{
	MPU_W_SDA(1);
	MPU_W_SCL(1);
	MPU_W_SDA(0);
	MPU_W_SCL(0);
}

void MPU_Stop(void)
{
	MPU_W_SDA(0);
	MPU_W_SCL(1);
	MPU_W_SDA(1);
}

void MPU_SendByte(uint8_t byte)
{
	for(int i=0;i<8;i++)
	{
	MPU_W_SDA((byte & (0x80 >> i)));
	MPU_W_SCL(1);
	MPU_W_SCL(0);
	}
}
uint8_t MPU_ReceiveByte(void){
	uint8_t byte=0x00;
	for(int i=0;i<8;i++)
	{
		MPU_W_SCL(1);
		if(MPU_R_SDA()==1){
		byte|=(0x80>>i);
		}
		MPU_W_SCL(0);
	}
	return byte;
}

void MPU_Send_ACK(uint8_t byte)
{
	
	MPU_W_SDA(byte);
	MPU_W_SCL(1);
	MPU_W_SCL(0);
}
uint8_t MPU_ReceiveACK(void){
	uint8_t byte;
		MPU_W_SDA(1);
		MPU_W_SCL(1);
		byte=MPU_R_SDA();
		MPU_W_SCL(0);
	return byte;
}

void MPU_WriteReg(uint8_t addres,uint8_t data)
{
	MPU_Start();
	MPU_SendByte(MPU6050_adr);
	MPU_ReceiveACK();
	MPU_SendByte(addres);
	MPU_ReceiveACK();
	MPU_SendByte(data);
	MPU_ReceiveACK();
	MPU_Stop();
}
void MPU_WriteReg_Multi(uint8_t addres,uint8_t data[],uint8_t n)
{
	MPU_Start();
	MPU_SendByte(MPU6050_adr);
	MPU_ReceiveACK();
	MPU_SendByte(addres);
	MPU_ReceiveACK();
	for(int i=0;i<n;i++){
	MPU_SendByte(data[i]);
	MPU_ReceiveACK();
}
	MPU_Stop();
}
uint8_t MPU_ReadReg(uint8_t addres)
{
	uint8_t data;
	MPU_Start();
	MPU_SendByte(MPU6050_adr);
	MPU_ReceiveACK();
	MPU_SendByte(addres);
	MPU_ReceiveACK();
	MPU_Start();
	MPU_SendByte(MPU6050_adr | 0x01);
	MPU_ReceiveACK();
	data=MPU_ReceiveByte();
	MPU_Send_ACK(1);
	MPU_Stop();
	return data;
}
void MPU_ReadReg_Multi(uint8_t addres,uint8_t data[],uint8_t n)
{
	MPU_Start();
	MPU_SendByte(MPU6050_adr);
	MPU_ReceiveACK();
	MPU_SendByte(addres);
	MPU_ReceiveACK();
	MPU_Start();
	MPU_SendByte(MPU6050_adr | 0x01);
	MPU_ReceiveACK();
	for(int i=0;i<n;i++)
	{
	data[i]=MPU_ReceiveByte();
	MPU_Send_ACK(1);
	}
	MPU_Stop();
}
void MPU_Init()
{
	MPU_I2C_Init();
	MPU_WriteReg(MPU_PWR_MGMT_1,0x01);            //解除睡眠，选择陀螺仪时钟
	MPU_WriteReg(MPU_PWR_MGMT_2,0x00);						//6个州均不待机
	MPU_WriteReg(MPU_SMPLRT_DIV,0x09);						//采样分频为10
	MPU_WriteReg(MPU_CONEIG ,0x06);								//滤波参数最大
	MPU_WriteReg(MPU_GYRO_CONFIG ,0x18);					//陀螺仪和加速度计都选择最大量程
	MPU_WriteReg(MPU_ACCEL_CONFIG,0x18);
}

void MPU6050_GetDate(angle *obj)
{
	uint8_t DataH,DataL;
	DataH=MPU_ReadReg(MPU_ACCEL_XOUT_H);
	DataL=MPU_ReadReg(MPU_ACCEL_XOUT_L);
	obj->AccX=(DataH<<8)|DataL;
	
	DataH=MPU_ReadReg(MPU_ACCEL_YOUT_H);
	DataL=MPU_ReadReg(MPU_ACCEL_YOUT_L);
	obj->AccY=(DataH<<8)|DataL;
	
	DataH=MPU_ReadReg(MPU_ACCEL_ZOUT_H);
	DataL=MPU_ReadReg(MPU_ACCEL_ZOUT_L);
	obj->AccZ=(DataH<<8)|DataL;
	
	DataH=MPU_ReadReg(MPU_GYRO_XOUT_H);
	DataL=MPU_ReadReg(MPU_GYRO_XOUT_L);
	obj->GYROX=(DataH<<8)|DataL;
	
	DataH=MPU_ReadReg(MPU_GYRO_YOUT_H);
	DataL=MPU_ReadReg(MPU_GYRO_YOUT_L);
	obj->GYROY=(DataH<<8)|DataL;
	
	DataH=MPU_ReadReg(MPU_GYRO_ZOUT_H);
	DataL=MPU_ReadReg(MPU_GYRO_ZOUT_L);
	obj->GYROZ=(DataH<<8)|DataL;
}
void MPU6050_GetDate_PIN(int16_t *ACCX,int16_t *ACCY,int16_t *ACCZ,int16_t *GYROX,int16_t *GYROY,int16_t *GYROZ)
{
	uint8_t DataH,DataL;
		DataH=MPU_ReadReg(MPU_ACCEL_XOUT_H);
		DataL=MPU_ReadReg(MPU_ACCEL_XOUT_L);
		*ACCX=(DataH<<8)|DataL;
		
		DataH=MPU_ReadReg(MPU_ACCEL_YOUT_H);
		DataL=MPU_ReadReg(MPU_ACCEL_YOUT_L);
		*ACCY=(DataH<<8)|DataL;
		
		DataH=MPU_ReadReg(MPU_ACCEL_ZOUT_H);
		DataL=MPU_ReadReg(MPU_ACCEL_ZOUT_L);
		*ACCZ=(DataH<<8)|DataL;
		
		DataH=MPU_ReadReg(MPU_GYRO_XOUT_H);
		DataL=MPU_ReadReg(MPU_GYRO_XOUT_L);
		*GYROX=(DataH<<8)|DataL;
		
		DataH=MPU_ReadReg(MPU_GYRO_YOUT_H);
		DataL=MPU_ReadReg(MPU_GYRO_YOUT_L);
		*GYROY=(DataH<<8)|DataL;
	
		DataH=MPU_ReadReg(MPU_GYRO_ZOUT_H);
		DataL=MPU_ReadReg(MPU_GYRO_ZOUT_L);
		*GYROZ=(DataH<<8)|DataL;
}