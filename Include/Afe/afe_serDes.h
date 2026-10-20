#ifndef AFE_SERDES_H
#define AFE_SERDES_H

#include <stdint.h>
#define AFE77D_NUM_SERDES_LANES_BITWISE  0x0F
/*
 * Poll and check the link status of all AFE77D SERDES
 * receiver lanes.
 *
 * allLaneStatus:
 *     bit N = 1 -> lane N adaptation successful
 *     bit N = 0 -> lane N adaptation failed
 *
 * For the 4-lane AFE77D configuration:
 *     0x0F = all lanes successful
 */
int afe_pollSerdesLinkStatusAllLanes(uint8_t *allLaneStatus);

#endif /* AFE_SERDES_H */
