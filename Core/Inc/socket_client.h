/*
 * client.h
 *
 *  Created on: Aug 11, 2025
 *      Author: hedg
 */

#ifndef INC_SOCKET_CLIENT_H_
#define INC_SOCKET_CLIENT_H_

#include <md5_old.h>             // Your MD5 implementation for Digest Auth
#include <stdint.h>

#include "wizchip_conf.h"    // W5500 driver
#include "socket.h"          // TCP socket API
#include <stdio.h>
#include <string.h>

// Camera connection details
#define CAMERA_IP   {192, 168, 1, 108}
#define CAMERA_PORT 80

// Login credentials
#define USERNAME    "admin"
#define PASSWORD    "sdfSDF543"

// URL path (not full URL, only the part after IP)
#define CAMERA_PATH "/cgi-bin/eventManager.cgi?action=attach&codes=[All]"



#endif /* INC_SOCKET_CLIENT_H_ */
