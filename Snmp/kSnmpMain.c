/*
 * snmpd.c
 */
/** @defgroup agent The Net-SNMP agent
 * The snmp agent responds to SNMP queries from management stations
 */
/* Portions of this file are subject to the following copyrights.  See
 * the Net-SNMP's COPYING file for more details and other copyrights
 * that may apply:
 */
/*
 * Copyright 1988, 1989 by Carnegie Mellon University
 * 
 * All Rights Reserved
 * 
 * Permission to use, copy, modify, and distribute this software and its 
 * documentation for any purpose and without fee is hereby granted, 
 * provided that the above copyright notice appear in all copies and that
 * both that copyright notice and this permission notice appear in 
 * supporting documentation, and that the name of CMU not be
 * used in advertising or publicity pertaining to distribution of the
 * software without specific, written prior permission.  
 * 
 * CMU DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE, INCLUDING
 * ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS, IN NO EVENT SHALL
 * CMU BE LIABLE FOR ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR
 * ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
 * WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
 * ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS
 * SOFTWARE.
 * *****************************************************************
 */
/*
 * Copyright ?2003 Sun Microsystems, Inc. All rights reserved.
 * Use is subject to license terms specified in the COPYING file
 * distributed with the Net-SNMP package.
 */

//snmp_agent_api - embedding an agent into a external application  
//SYNOPSIS
#include <net-snmp/net-snmp-config.h>
#include <net-snmp/net-snmp-includes.h>
#include <net-snmp/agent/net-snmp-agent-includes.h>
#include <arpa/inet.h>
#include "kSubAgent.h"
#include "kSnmpMain.h"

//config for trap and agent snmp
char agentConfigName[]  = "snmpmaster";
char *StrIP = "000.000.000.000";

struct in_addr ipv4num;

void register_trap(char *trapstr)
{
	char trap_tag[20];
	char trap_str[64];
	const char *tag;

	printf("add trap2sink: %s\n", trapstr);

	strcpy(trap_tag, "trap2sink");
	strcpy(trap_str, trapstr);
	tag = trap_tag;

	snmpd_parse_config_trap2sink(tag, trap_str);
}

extern struct config_line *
register_app_config_handler(const char *token,
                            void (*parser) (const char *, char *),
                            void (*releaser) (void), const char *help);
void snmp_reinint()
{
	register_app_config_handler("trap2sink",
							  snmpd_parse_config_trap2sink, 
							  snmpd_free_trapsinks,
							  "[-profile p] [-name n] [-tag t] host [community] [port]");
	register_app_config_handler("informsink",
							  snmpd_parse_config_informsink,
							  snmpd_free_trapsinks,
							  "[-profile p] [-name n] [-tag t] host [community] [port]");

  	register_app_config_handler("trapsess",
							  snmpd_parse_config_trapsess,
							  snmpd_free_trapsinks,
							  "[-profile p] [-name n] [-tag t] [snmpcmdargs] host");

  	snmpd_free_trapsinks();							  
  	init_agent(agentConfigName);
 	 printf("SNMP Main Started !!\n");  

  //  `yourappname' will be used to read yourappname.conf files. //
 	init_snmp(agentConfigName);
  	printf("SNMP Re-Init !!\n");  
						  						  
}

void snmp_main()
{
  int agentx_subagent = 0; //0 MasterAgent, 1 subagent

  snmp_enable_stderrlog();

  /*  If we're an AgentX subagent...  */
  if (agentx_subagent) {
      /* ...make us an AgentX client.  */
      netsnmp_ds_set_boolean(NETSNMP_DS_APPLICATION_ID,
                             NETSNMP_DS_AGENT_ROLE, 1);
      printf("SNMP agentx_subagent Started !!\n");  
  }

  init_agent(agentConfigName);
  printf("SNMP Main Started !!\n");  

  /*  Initialize your MIB code here.  */
  init_KddiSNMPObjects();

  /*  `yourappname' will be used to read yourappname.conf files.  */
  init_snmp(agentConfigName);
  printf("SNMP Init %d!!\n",agentx_subagent);   

  /*  If we're going to be a SNMP master agent...  */
  if (!agentx_subagent)
  {
    printf("init_master_agent\n");
      init_master_agent();  /*  Listen on default port (161).  */
	  printf("SNMP Master-Agent Init !!\n");  
  }

  // KDDI DR Server trap IP Address ��� //
  	struct in_addr ip_addr;
	ip_addr.s_addr = strMibData.emsIPAddress2;
	StrIP = inet_ntoa(ip_addr);
	//StrIP = "testsnmp.ddns.net";
	//strcpy(StrIP, "testsnmp.ddns.net");

	strcat(StrIP, SNMP_PORT_COMMUNITY);
	printf("set emsIPAddress2 : %s\n", StrIP);				
	register_trap(StrIP);
	
  // KDDI Network�κ��� ���� target IP �ּ�  //
  	ip_addr.s_addr = strMibData.emsIPAddress1;
	StrIP = inet_ntoa(ip_addr);
	//strcpy(StrIP, "testsnmp.ddns.net");
  	strcat(StrIP, SNMP_PORT_COMMUNITY);
  	printf("set emsIPAddress1: %s\n", StrIP); 			  
  	register_trap(StrIP);
  	strMibData.ready_trap = 1;
  //  Your main loop here...  //
  while (1) {
      /* if you use select(), see snmp_api(3) */
      /*     --- OR ---  */
	agent_check_and_process(1); /* 0 == don't block */  

	// printf("SNMP Master-Agent Process !!\n");  
	//  seconds_sleep(2);


  }

  /*  At shutdown time:  */
  snmp_shutdown(agentConfigName);
}




