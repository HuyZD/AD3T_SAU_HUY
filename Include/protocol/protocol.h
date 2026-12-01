

#ifndef __PROTOCOL_H__
#define __PROTOCOL_H__

extern void init_protocol(void); 

int value_is_integer(double value);
int write_u8(uint8_t *dst, double value, double min_value, double max_value);
int write_u16(uint8_t *dst, double value, double min_value, double max_value);
int write_s16_x100(uint8_t *dst, double value, double min_value, double max_value);
int write_s16_raw(uint8_t *dst, double value);
void set_control_mask(uint8_t *body, uint8_t mask_index, uint8_t mask_bit);


#endif
