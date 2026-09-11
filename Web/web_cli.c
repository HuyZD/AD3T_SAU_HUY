/*	repeater_cli.c
 *	Repeater API
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/poll.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/stat.h>
#include <signal.h>

#include <arpa/inet.h>
#include <signal.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <sqlite3.h>
#include <netdb.h>		/* getaddrinfo, getnameinfo */
#include <time.h>
#include "stddefs.h"
#include "config.h"
#include "web.h"
#include "fpga.h"
#include "repeater.h"   
#include "log.h" 

//#include <sys/socket.h>
//#include <netinet/in.h>
//#include <net/if.h>
//#include <netinet/ether.h>


void saveIpv4Eth0Config(struct repeater_struct *pdev);    /*Wan*/
void saveIpv4Eth1Config(struct repeater_struct *pdev);    /*Lan*/

void saveWanConfig(struct repeater_struct *pdev); 

char *WebHelp[] = {
    "Log Page:0", 
    "Dashboard Page:1", 
    "Band Select Page:2", 
    "Set Param Page:3", 
    "Set Alarms Page:4", 
    "Sys Common Page:5", 
    "Sys Band Page:6", 
    "ICS Page:7", 
    "Spectrum Page:8", 
    "Download Page:9", 
    "Dry Contact Page:10", 
    "Tbl Page:11", 
    "BMS Page:12", 
    "Wizard Page:13", 
    "Status & Config Page:14", 
    "Chan Status Page:15", 
    "Chan Config Page:16", 
    "Network Page:17", 
    "Notification Page:18", 
    "Date & Time Page:20", 
    0
};

int 
Web(int argc, char *argv[])
{
    char                    *arg1, *arg2, *arg3, *arg4;
	int                      ret,i;
    int                      opt; 
    int                      val=0, enable=1;
    struct repeater_struct  		*pdev;
	FILE                    *fp;         
	char                     str[100];

    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }
    
    pdev = getRptDev();
    
    while((opt=getopt(argc,argv,"v:ed")) != -1) {
        switch (opt) {
            case 'v':
            	val = (int)strtoul(optarg,0,0);    
            	current_page = val;
                break;
            case 'e':
                enable = 1;
                break;
            case 'd':
                enable = 0;
                break;
            default:				
                return(0);
        }
    }    
    arg1 = argv[optind];
    arg2 = argv[optind+1];
    if(arg1==NULL) {
        printf("No arguments, exiting... use help\n");
        return -1;
    }    
    
    if(enable) {
        if (strcmp(arg1, "ack") == 0) {
            debug_log |= WEB_ACK_LOG;                
            printf("Web task Log Enable : 0x%04x\n", debug_log);
        	printf("current_page:%d\n",current_page);
        }
        else if(strcmp(arg1, "req") == 0) {
            debug_log |= WEB_REQ_LOG;                                
            printf("Web task Log Enable : 0x%04x\n", debug_log);
        }
        else if(strcmp(arg1,"ctrl") == 0) {
            debug_log |= WEB_CTRL_LOG;                                
            printf("Web task Log Enable : 0x%04x\n", debug_log);
        }
        else if(strcmp(arg1,"mem") == 0) {
            debug_log |= WEB_MEMINFO_LOG;                                
            printf("Web task Log Enable : 0x%04x\n", debug_log);
        }
        else if(strcmp(arg1, "all") == 0) {
            debug_log |= WEB_ACK_LOG;                                
            debug_log |= WEB_REQ_LOG;                                
            debug_log |= WEB_CTRL_LOG;                                
            debug_log |= WEB_MEMINFO_LOG;                                
            printf("Web task Log All Enable : 0x%04x\n", debug_log);
        }
    }
    else {
        if (strcmp(arg1, "ack") == 0) {
            if ((debug_log & WEB_ACK_LOG) == WEB_ACK_LOG) {
                debug_log ^= WEB_ACK_LOG;
                printf("Web task Log Disable : 0x%04x\n", debug_log);
            }                
        }    
        else if (strcmp(arg1, "req") == 0) {
            if ((debug_log & WEB_REQ_LOG) == WEB_REQ_LOG) {
                debug_log ^= WEB_REQ_LOG;
                printf("Web task Log Disable : 0x%04x\n", debug_log);
            }                
        }    
        else if (strcmp(arg1, "ctrl") == 0) {
            if ((debug_log & WEB_CTRL_LOG) == WEB_CTRL_LOG) {
                debug_log ^= WEB_CTRL_LOG;
                printf("Web task Log Disable : 0x%04x\n", debug_log);
            }                
        }    
        else if(strcmp(arg1,"mem") == 0) {
            if ((debug_log & WEB_MEMINFO_LOG) == WEB_MEMINFO_LOG) {
                debug_log ^= WEB_MEMINFO_LOG;
                printf("Web task Log Disable : 0x%04x\n", debug_log);
            }                
        }
        else if (strcmp(arg1, "all") == 0) {
            if ((debug_log & WEB_CTRL_LOG) == WEB_CTRL_LOG) {
                debug_log ^= WEB_CTRL_LOG;
            }                
            if ((debug_log & WEB_REQ_LOG) == WEB_REQ_LOG) {
                debug_log ^= WEB_REQ_LOG;
            }                
            if ((debug_log & WEB_CTRL_LOG) == WEB_CTRL_LOG) {
                debug_log ^= WEB_CTRL_LOG;
            }                
            if ((debug_log & WEB_MEMINFO_LOG) == WEB_MEMINFO_LOG) {
                debug_log ^= WEB_MEMINFO_LOG;
            }                
            printf("Web task Log All Disable : 0x%04x\n", debug_log);
        }           
    } 
    
	if (strcmp(arg1, "restart") == 0) {
		system("/arm/httpd-2.4.23/bin/apachectl -k restart");
		printf("\r apache server restart...\n");
	}
	else if (strcmp(arg1, "help") == 0) {
		for(i=0;i<20;i++) 
		printf("%s\n",WebHelp[i]);
	}
	else if (strcmp(arg1, "ntp") == 0) {
        char *hostn = "time.window.com";
	    ntpdate(hostn);
	}
	else if (strcmp(arg1, "sts") == 0) {
        if(arg2==NULL) {
            printf("not exist second arguments, exiting... use help\n");
            return -1;
        }    

    	else if (strcmp(arg2, "ip") == 0) {
            getIPAddress();
            getIPAddressLan();
        }
    	else if (strcmp(arg2, "mac") == 0) {
            getMacAddr(); 
        }
        else if (strcmp(arg2, "info") == 0) {
            getIPAddress();
            getIPAddressLan();
            getMacAddr();
        }
    }    
	else if (strcmp(arg1, "ip") == 0) {
        if(arg2==NULL) {
            printf("not exist second arguments, exiting... use help\n");
            return -1;
        }    
    	if (strcmp(arg2, "write") == 0) {
            saveIpv4Eth0Config(pdev);
            printf("saveIpv4Eth0Config\n");
        }
    }    
	else if (strcmp(arg1, "config") == 0) {
        if(arg2==NULL) {
            printf("not exist second arguments, exiting... use help\n");
            return -1;
        }    
    	else if (strcmp(arg2, "ip") == 0) {
            system("ifconfig eth1 192.168.0.203");
        }
    	else if (strcmp(arg2, "subnet") == 0) {
            system("ifconfig eth1 netmask 225.255.255.0");
        }
    	else if (strcmp(arg2, "gate") == 0) {
            system("route add default gw 192.168.0.3");
        }
    	else if (strcmp(arg2, "dns") == 0) {
            getDnsAddr(); 
        }
        else if (strcmp(arg2, "info") == 0) {
            getIPAddress();
            getMacAddr();
        }
    }    
    else
    {

    }     
        
}

int getIPAddress(void)
{
//	int sock;
//	struct ifreq ifr;
//	struct sockaddr_in *sin;
//	repeater_struct *pdev;
//	
//	pdev = getRptDev();
//
//	sock = socket(AF_INET, SOCK_STREAM, 0);
//
//	if (sock < 0) 
//	{
//		printf("    error sock_fd:%d\n",sock);
//		return 0;
//	}
//
//	strcpy(ifr.ifr_name, "eth0");
//	if (ioctl(sock, SIOCGIFADDR, &ifr)< 0)    
//	{
//		printf("    error eth0:%d\n",sock);
//		close(sock);
//		return 0;
//	}
//	
//	sin = (struct sockaddr_in*)&ifr.ifr_addr;
//	memset(pdev->net.w_ipaddr,0x0,sizeof(pdev->net.w_ipaddr));
//	//strcpy(pdev->ip_addr, inet_ntoa(sin->sin_addr));
//	memcpy(pdev->net.w_ipaddr,(void *)&sin->sin_addr,sizeof(sin->sin_addr));
//	//printf("..inet addr:%s\n",pdev->str_ip_addr);
//	printf("[eth0] addr:%d.%d.%d.%d\n",pdev->net.w_ipaddr[0],pdev->net.w_ipaddr[1],pdev->net.w_ipaddr[2],pdev->net.w_ipaddr[3]);
//	close(sock);
	return 1;
}                              


int getIPAddressLan(void)
{
//	int sock;
//	struct ifreq ifr;
//	struct sockaddr_in *sin;
//	repeater_struct *pdev;
//	
//	pdev = getRptDev();
//
//	sock = socket(AF_INET, SOCK_STREAM, 0);
//
//	if (sock < 0) 
//	{
//		printf("    error sock_fd:%d\n",sock);
//		return 0;
//	}
//
//	strcpy(ifr.ifr_name, "eth1");
//	if (ioctl(sock, SIOCGIFADDR, &ifr)< 0)    
//	{
//		printf("    error eth1:%d\n",sock);
//		close(sock);
//		return 0;
//	}
//	
//	sin = (struct sockaddr_in*)&ifr.ifr_addr;
//	memset(pdev->net.l_ipaddr,0x0,sizeof(pdev->net.l_ipaddr));
//	//strcpy(pdev->ip_addr, inet_ntoa(sin->sin_addr));
//	memcpy(pdev->net.l_ipaddr,(void *)&sin->sin_addr,sizeof(sin->sin_addr));
//	//printf("..inet addr:%s\n",pdev->str_ip_addr);
//	printf("[eth1] addr:%d.%d.%d.%d\n",pdev->net.l_ipaddr[0],pdev->net.l_ipaddr[1],pdev->net.l_ipaddr[2],pdev->net.l_ipaddr[3]);
//	close(sock);
	return 1;
}                              

int getMacAddr(void)
{
//	int sock;
//	struct ifreq ifr;
//	struct sockaddr_in *sin;
//	repeater_struct *pdev;
//	char    mac_adr[18] = {0,};
//	char    mac[64];
//	
//	pdev = getRptDev();
//
//	sock = socket(AF_INET, SOCK_STREAM, 0);
//
//	if (sock < 0) 
//	{
//		printf("    error sock_fd:%d\n",sock);
//		return 0;
//	}
//
//	strcpy(ifr.ifr_name, "eth0");
//	if (ioctl(sock, SIOCGIFHWADDR, &ifr)< 0)    
//	{
//		printf("    error eth0:%d\n",sock);
//		close(sock);
//		return 0;
//	}
//	
//	memcpy(&pdev->net.ip_mac[0], (unsigned char *)&ifr.ifr_hwaddr.sa_data,sizeof(pdev->net.ip_mac));
//	
//	printf("[eth0] mac:%02x:%02x:%02x:%02x:%02x:%02x\n",pdev->net.ip_mac[0],pdev->net.ip_mac[1],pdev->net.ip_mac[2],pdev->net.ip_mac[3],pdev->net.ip_mac[4],pdev->net.ip_mac[5]);
//	sprintf(mac,"echo %02x:%02x:%02x:%02x:%02x:%02x > /private/mac",pdev->net.ip_mac[0],pdev->net.ip_mac[1],pdev->net.ip_mac[2],pdev->net.ip_mac[3],pdev->net.ip_mac[4],pdev->net.ip_mac[5]);
//	system(mac);
//	chmod("/private/mac",0777);
//	
//	close(sock);
	return 1;
}


int getMacAddrLan(void)
{
//	int sock;
//	struct ifreq ifr;
//	struct sockaddr_in *sin;
//	repeater_struct *pdev;
//	char    mac_adr[18] = {0,};
//	char    mac[64];
//	unsigned char              ip_mac[6];
//	
//	pdev = getRptDev();
//	
//	sock = socket(AF_INET, SOCK_STREAM, 0);
//	
//	if (sock < 0) 
//	{
//	    printf("    error sock_fd:%d\n",sock);
//	    return 0;
//	}
//	
//	strcpy(ifr.ifr_name, "eth1");
//	if (ioctl(sock, SIOCGIFHWADDR, &ifr)< 0)    
//	{
//	    printf("    error eth1:%d\n",sock);
//	    close(sock);
//	    return 0;
//	}
//	
//	memcpy(&ip_mac[0], (unsigned char *)&ifr.ifr_hwaddr.sa_data,sizeof(pdev->net.ip_mac));
//	
//	printf("[eth1] mac:%02x:%02x:%02x:%02x:%02x:%02x\n",ip_mac[0],ip_mac[1],ip_mac[2],ip_mac[3],ip_mac[4],ip_mac[5]);    
//	close(sock);
    return 1;
}

int getDnsAddr(void) 
{
//	struct addrinfo hints, *res, *res0;
//	int error;	
// 
//	/*
//	 * Request only one socket type from getaddrinfo(). Else we
//	 * would get both SOCK_DGRAM and SOCK_STREAM, and print two
//	 * copies of each numeric address.
//	 */
//	memset(&hints, 0, sizeof hints);
//	hints.ai_family = PF_UNSPEC;     /* IPv4, IPv6, or anything */
//	hints.ai_socktype = SOCK_DGRAM;  /* Dummy socket type */
// 
//	/*
//	 * Use getaddrinfo() to resolve "www.kame.net" and allocate
//	 * a linked list of addresses.
//	 */
//	error = getaddrinfo("www.kame.net", NULL, &hints, &res0);
//	if (error) {
//		fprintf(stderr, "1.%s\n", gai_strerror(error));
//		return -1;
//	}
//	else {
//	    printf("get addr\n");
//	}
// 
//	/* Iterate the linked list. */
//	for (res = res0; res; res = res->ai_next) {
//		/*
//		 * Use getnameinfo() to convert res->ai_addr to a
//		 * printable string.
//		 *
//		 * NI_NUMERICHOST means to present the numeric address
//		 * without doing reverse DNS to get a domain name.
//		 */
//		error = getnameinfo(res->ai_addr, res->ai_addrlen,
//		    host, sizeof host, NULL, 0, NI_NUMERICHOST);
// 
//		if (error) {
//			fprintf(stderr, "2.%s\n", gai_strerror(error));
//		} else {
//			/* Print the numeric address. */
//			printf("3.%s\n", host);
//		}
//	}
// 
//	/* Free the linked list. */
//	freeaddrinfo(res0);
 
	return 0;     
}



int ntpdate(char *hostname) {
//    char                        *hostname=(char *)"200.20.186.76";    //"ntp.ewha.or.kr";//(char *)"200.20.186.76";
//    char                        *hostname=(char *)"time.bora.net";    //"ntp.ewha.or.kr";//(char *)"200.20.186.76";
    char                        *host;                       //"ntp.ewha.or.kr";//(char *)"200.20.186.76";
    int                         portno=123;                      //NTP is port 123
    int                         i,err;                               // misc var i
    unsigned char               msg[48]={010,0,0,0,0,0,0,0,0};   // the packet we send
    unsigned long               buf[1024];                       // the buffer we get back
    struct protoent             *proto;     
    struct sockaddr_in          server_addr;
    int                         sc;                           // socket
    long                        tmit;                            // the time -- This is a time_t sort of
    struct tm                   *t;
    char                        cmd[64];
    int                         len=0;
    struct hostent              *tmp = 0;
    
    //#we use the system call to open a UDP socket
    //socket(SOCKET, PF_INET, SOCK_DGRAM, getprotobyname("udp")) or die "socket: $!";
    host = (char *)hostname;
    printf("[ntpdate] hostname:%s\n",host);
    proto=getprotobyname("udp");

    printf("proto:%d\n",proto);
    sc=socket(PF_INET, SOCK_DGRAM, proto->p_proto);
	//perror("socket");
    //
    tmp = gethostbyname(host);
    printf("h_name: %s\n", tmp->h_name);


    err = 0;
    i=0;
    while(tmp->h_addr_list[i] != NULL) {
        printf("ip[%d]:%s\n",i,inet_ntoa((struct in_addr) *((struct in_addr *) tmp->h_addr_list[0])));
        i++;
    }

    //#convert hostname to ipaddress if needed
    //ipaddr   = inet_aton($HOSTNAME);
    memset( &server_addr, 0, sizeof( server_addr ));
    server_addr.sin_family=AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(inet_ntoa( (struct in_addr) *((struct in_addr *) tmp->h_addr_list[0])));
    server_addr.sin_port=htons(portno);
    
    /*
     * build a message.  Our message is all zeros except for a one in the
     * protocol version field
     * msg[] in binary is 00 001 000 00000000 
     * it should be a total of 48 bytes long
    */
    
    // send the data
    err=sendto(sc,msg,sizeof(msg),0,(struct sockaddr *)&server_addr,sizeof(server_addr));
    printf("NTP Server Req : [%d]\n",i);
    
//	perror("sendto");
    if(err<0) {
        return -1;
    }
    // get the data back
    struct sockaddr saddr;
    socklen_t saddr_l = sizeof (saddr);
    err=recvfrom(sc,buf,48,0,&saddr,&saddr_l);
    close(sc);       
    /*
     * The high word of transmit time is the 10th word we get back
     * tmit is the time in seconds not accounting for network delays which
     * should be way less than a second if this is a local NTP server
     */    
    tmit=ntohl((time_t)buf[4]);    //# get transmit time
    /*
     * Convert time to unix standard time NTP is number of seconds since 0000
     * UT on 1 January 1900 unix time is seconds since 0000 UT on 1 January
     * 1970 There has been a trend to add a 2 leap seconds every 3 years.
     * Leap seconds are only an issue the last second of the month in June and
     * December if you don't try to set the clock then it can be ignored but
     * this is importaint to people who coordinate times with GPS clock sources.
     */
    
    tmit-= 2208988800U; 
    /* use unix library function to show me the local time (it takes care
     * of timezone issues for both north and south of the equator and places
     * that do Summer time/ Daylight savings time.
     */
      
    //#compare to system time
    printf("Time1: %s",ctime(&tmit));
    
    /**/
    tmit +=60*60*9;
    printf("Time2: %s",ctime(&tmit));    


    t = localtime(&tmit);
    
    memset(cmd,0x0,sizeof(cmd));
    
	len += sprintf(cmd,"date -s \"%4d-",t->tm_year + 1900);
 		
	if(t->tm_mon + 1<10) {
		len += sprintf(cmd+len,"0%1d-",t->tm_mon + 1); 
	}
	else {
		len += sprintf(cmd+len,"%2d-",t->tm_mon + 1); 
	}	

	if(t->tm_mday<10) {
		len += sprintf(cmd+len,"0%1d",t->tm_mday); 
	}
	else {
		len += sprintf(cmd+len,"%2d",t->tm_mday); 
	}	
	
	if(t->tm_hour<10) {
		len += sprintf(cmd+len," 0%1d:",t->tm_hour); 
	}
	else {
		len += sprintf(cmd+len," %2d:",t->tm_hour); 
	}	

	if(t->tm_min<10) {
		len += sprintf(cmd+len,"0%1d:",t->tm_min); 
	}
	else {
		len += sprintf(cmd+len,"%2d:",t->tm_min); 
	}	

	if(t->tm_sec<10) {
		len += sprintf(cmd+len,"0%1d\"",t->tm_sec); 
	}
	else {
		len += sprintf(cmd+len,"%2d\"",t->tm_sec); 
	}	
	
    printf("%s\n",cmd);
    
    //sprintf(cmd,"date -s %d-%d-%d %d:%d:%d",   t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec);

    //system(cmd);
}

int ntpClient(char *server_n) {
    char                   *port = NTP_DEFAULT_PORT;
    int                    server_sock, status, i;
    struct addrinfo hints, *servinfo, *ap;
    struct                 tm *t;   

    printf("[ntp]server:%s\n",server_n);

    socklen_t addrlen = sizeof(struct sockaddr_storage);

    ntp_packet packet = { .flags = NTP_FLAGS }; // populate the struct
    hints = (struct addrinfo) { .ai_family = AF_UNSPEC, .ai_socktype = SOCK_DGRAM };

    if((status = getaddrinfo(server_n, port, &hints, &servinfo)) != 0) {
        fprintf(stderr, "getaddrinfo() NTP Server error: %s\n", gai_strerror(status));
        return -1;
        //exit(2);
    }

    for(ap = servinfo; ap != NULL; ap = ap->ai_next) {
        server_sock = socket(ap->ai_family, ap->ai_socktype, ap->ai_protocol);
        if(server_sock == -1)
            continue;
        break;
    }

    if (ap == NULL) {
        fprintf(stderr, "socket() error\n");
        return -1;
    }

    // Send the structure to the server
    // printf("host ip:");
    // for(i=2; i<6; i++) {
    //     printf("%d.",ap->ai_addr->sa_data[i]);
    // }
    // printf("\n");
    if((status = sendto(server_sock, &packet, sizeof(packet), 0, ap->ai_addr, addrlen)) == -1) {
        perror("sendto() error");
        return -1;
    }

    // Send the structure to the server
    if((status = recvfrom(server_sock, &packet, sizeof(packet), 0, ap->ai_addr, &addrlen)) == -1) {
        perror("recvfrom() error");
        return -1;
    }
    freeaddrinfo(servinfo);
    close(server_sock);

    packet.recv_ts_secs = ntohl(packet.recv_ts_secs);

    // The number of seconds we get back from the server is equal to the no. of
    // seconds since Jan 1, 1900. Since Unix time starts from Jan 1, 1970, we
    // subtract 70 years worth of seconds from Jan 1, 1990.

    time_t time_struct = (time_t) packet.recv_ts_secs - UNIX_OFFSET;
    printf("Time: %s", ctime(&time_struct));

    t = localtime(&time_struct); // �� ������ �ð��� �и��Ͽ� ����ü�� �ֱ�
    
    char date[64];
    int len =0;
    len = sprintf(date,"%4d-",t->tm_year + 1900);
        
    if(t->tm_mon + 1<10) {
        len += sprintf(date+len,"0%1d-",t->tm_mon + 1); 
    }
    else {
        len += sprintf(date+len,"%2d-",t->tm_mon + 1); 
    }   

    if(t->tm_mday<10) {
        len += sprintf(date+len,"0%1d",t->tm_mday); 
    }
    else {
        len += sprintf(date+len,"%2d",t->tm_mday); 
    }   
    
    if(t->tm_hour<10) {
        len += sprintf(date+len," 0%1d:",t->tm_hour); 
    }
    else {
        len += sprintf(date+len," %2d:",t->tm_hour); 
    }   

    if(t->tm_min<10) {
        len += sprintf(date+len,"0%1d:",t->tm_min); 
    }
    else {
        len += sprintf(date+len,"%2d:",t->tm_min); 
    }   

    if(t->tm_sec<10) {
        len += sprintf(date+len,"0%1d",t->tm_sec); 
    }
    else {
        len += sprintf(date+len,"%2d",t->tm_sec); 
    }      

    char cmd[52];
    sprintf(cmd, "date -s '%s'", date);
    printf("cmd:%s\n",cmd);
    system(cmd);
    system("hwclock -w");
    system("sync");
} 

void getNetworkInfo(void) {
    printf("\n[Network]\n");           
    printf("[ipv4]\n");           
    getIPAddress(); 	// eth0 
    getMacAddr();

    printf("[ipv4]\n");           
    getIPAddressLan();  // eth1 
    getMacAddrLan();
    printf("\n");
    
}

void saveIpv4Eth0Config(struct repeater_struct *pdev) 	
{
//	int				fd,len=0;
//	char            buf[256]={0,0,};
//	
//	len=sprintf(buf,"ifconfig eth0 inet %d.%d.%d.%d netmask %d.%d.%d.%d\n",pdev->net.w_ipaddr[0],pdev->net.w_ipaddr[1],pdev->net.w_ipaddr[2],pdev->net.w_ipaddr[3],pdev->net.w_subnet[0],pdev->net.w_subnet[1],pdev->net.w_subnet[2],pdev->net.w_subnet[3]);
//	sprintf(buf+len,"route add default gw %d.%d.%d.%d eth0\n",pdev->net.w_gateway[0],pdev->net.w_gateway[1],pdev->net.w_gateway[2],pdev->net.w_gateway[3]);
//	
//	if(0<(fd=open(IPV4_WAN_PATH, O_WRONLY | O_SYNC | O_CREAT | O_TRUNC,777)))
//	{
//	    write(fd,(char *)&buf,strlen(buf));
//	}
//	else
//	{
//	   printf( "[saveIpv4Eth0Config] open file fail\n");
//	}
//	close(fd);
//	
//	memset(buf,0x0,sizeof(buf));
//	len=sprintf(buf,"nameserver %d.%d.%d.%d\n",pdev->net.w_dns1[0],pdev->net.w_dns1[1],pdev->net.w_dns1[2],pdev->net.w_dns1[3]);
//	sprintf(buf+len,"nameserver %d.%d.%d.%d\n",pdev->net.w_dns2[0],pdev->net.w_dns2[1],pdev->net.w_dns2[2],pdev->net.w_dns2[3]);
//	
//	if(0<(fd=open(IPV4_WAN_DNS_PATH, O_WRONLY | O_SYNC | O_CREAT | O_TRUNC,777)))
//	{
//	    write(fd,(char *)&buf,strlen(buf));
//	}
//	else
//	{
//	   printf( "[saveIpv4Eth0Config] dns open file fail\n");
//	}
//	close(fd);
//	
//	
//	system("sh /etc/init.d/ipv4_eth0_config.sh");
//	system("cp -f /etc/init.d/resolv.conf /etc/");
}

void saveIpv4Eth1Config(struct repeater_struct *pdev) 	
{
//	int				fd,len=0;
//	char            buf[256]={0,0,};
//	
//	len=sprintf(buf,"ifconfig eth1 inet %d.%d.%d.%d netmask %d.%d.%d.%d\n",pdev->net.l_ipaddr[0],pdev->net.l_ipaddr[1],pdev->net.l_ipaddr[2],pdev->net.l_ipaddr[3],pdev->net.l_subnet[0],pdev->net.l_subnet[1],pdev->net.l_subnet[2],pdev->net.l_subnet[3]);
//	sprintf(buf+len,"route add default gw %d.%d.%d.%d eth1\n",pdev->net.l_gateway[0],pdev->net.l_gateway[1],pdev->net.l_gateway[2],pdev->net.l_gateway[3]);
//	
//	if(0<(fd=open(IPV4_LAN_PATH, O_WRONLY | O_SYNC | O_CREAT | O_TRUNC,777)))
//	{
//	    write(fd,(char *)&buf,strlen(buf));
//	}
//	else
//	{
//	   printf( "[saveIpv4Eth1Config] open file fail\n");
//	}
//	close(fd);
}

void saveWanConfig(struct repeater_struct *pdev) 	
{
//	int				fd,len=0;
//	char            buf[256]={0,0,};
//	
//	len=sprintf(buf,"ifconfig eth1 inet %d.%d.%d.%d netmask %d.%d.%d.%d\n",pdev->net.l_ipaddr[0],pdev->net.l_ipaddr[1],pdev->net.l_ipaddr[2],pdev->net.l_ipaddr[3],pdev->net.l_subnet[0],pdev->net.l_subnet[1],pdev->net.l_subnet[2],pdev->net.l_subnet[3]);
//	sprintf(buf+len,"route add default gw %d.%d.%d.%d eth1\n",pdev->net.l_gateway[0],pdev->net.l_gateway[1],pdev->net.l_gateway[2],pdev->net.l_gateway[3]);
//	
//	if(0<(fd=open(IPV4_WAN_CONFIG, O_WRONLY | O_SYNC | O_CREAT | O_TRUNC,777)))
//	{
//	    write(fd,(char *)&buf,strlen(buf));
//	}
//	else
//	{
//	   printf( "[saveIpv4Eth1Config] open file fail\n");
//	}
//	close(fd);
}

// Function to get time from NTP and set RTC
// Returns 0 on success, -1 on failure
int update_time_from_ntp_and_set_rtc(const char *ntp_server_host, const char *rtc_device_path) {
    int attempt_count = 0;
    time_t ntp_time_sec_raw = 0; // Raw NTP time (seconds since 1900)
    int ntp_request_successful = 0;

    // printf("Attempting to get NTP time from %s (Max attempts: %d, Timeout per attempt: %ds)\n",
        //    ntp_server_host, MAX_NTP_ATTEMPTS, NTP_RECEIVE_TIMEOUT_SECONDS);

    while (attempt_count < MAX_NTP_ATTEMPTS && !ntp_request_successful) {
        attempt_count++;
       // printf("NTP Request - Attempt %d of %d:\n", attempt_count, MAX_NTP_ATTEMPTS);

        if (attempt_count > 1) {
         //   printf("  Waiting %d seconds before retrying...\n", NTP_RETRY_DELAY_SECONDS);
            sleep(NTP_RETRY_DELAY_SECONDS);
        }

        int sockfd = -1; // Initialize sockfd
        my_ntp_packet_t packet;
        struct sockaddr_in server_addr;
        struct hostent *server_info;

        // 1. Create UDP socket
        sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (sockfd < 0) {
            perror("  ERROR opening socket");
            // Serious error, no need to retry if socket cannot be opened
            if (attempt_count >= MAX_NTP_ATTEMPTS) return -1; // Exit if out of attempts
            continue; // Retry if there are attempts left
        }

        // 2. Resolve NTP server name (do this each time to potentially get a different IP from the pool)
        server_info = gethostbyname(ntp_server_host);
        if (server_info == NULL) {
            fprintf(stderr, "  ERROR, no such host as %s (h_errno: %d)\n", ntp_server_host, h_errno);
            close(sockfd);
            if (attempt_count >= MAX_NTP_ATTEMPTS) return -1;
            continue;
        }

        char ip_str[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, server_info->h_addr_list[0], ip_str, sizeof(ip_str));
       // printf("  Resolved %s to IP: %s\n", ntp_server_host, ip_str);

        // Set up server address
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        memcpy((char *)&server_addr.sin_addr.s_addr, (char *)server_info->h_addr, server_info->h_length);
        server_addr.sin_port = htons(NTP_PORT);

        // 3. Prepare NTP request packet
        memset(&packet, 0, sizeof(my_ntp_packet_t));
        packet.li_vn_mode = 0x1B; // LI=0, VN=3, Mode=3 (Client)

        // 4. Send NTP packet
       // printf("  Sending NTP request to %s:%d...\n", ip_str, NTP_PORT);
        if (sendto(sockfd, &packet, sizeof(my_ntp_packet_t), 0, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("  ERROR sending NTP packet");
            close(sockfd);
            if (attempt_count >= MAX_NTP_ATTEMPTS) return -1;
            continue;
        }

        // Set timeout for receiving response
        struct timeval receive_timeout;
        receive_timeout.tv_sec = NTP_RECEIVE_TIMEOUT_SECONDS;
        receive_timeout.tv_usec = 0;
        if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (char *)&receive_timeout, sizeof(receive_timeout)) < 0) {
            perror("  ERROR setsockopt SO_RCVTIMEO failed");
            close(sockfd);
            if (attempt_count >= MAX_NTP_ATTEMPTS) return -1;
            continue;
        }

        // 5. Receive NTP response
       // printf("  Waiting for NTP response (timeout: %ds)...\n", NTP_RECEIVE_TIMEOUT_SECONDS);
        int n = recvfrom(sockfd, &packet, sizeof(my_ntp_packet_t), 0, NULL, NULL);

        if (n < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                fprintf(stderr, "  ERROR: NTP response timeout (errno %d: %s).\n", errno, strerror(errno));
            } else {
                fprintf(stderr, "  ERROR receiving NTP response (errno %d: %s).\n", errno, strerror(errno));
            }
            close(sockfd);
            if (attempt_count >= MAX_NTP_ATTEMPTS) return -1;
            continue;
        }

        close(sockfd); // Close socket after receiving or error

        if (n < (int)sizeof(my_ntp_packet_t)) { // Must cast sizeof to int for comparison with n
            fprintf(stderr, "  ERROR: Received incomplete NTP packet (size: %d, expected: %zu).\n", n, sizeof(my_ntp_packet_t));
            if (attempt_count >= MAX_NTP_ATTEMPTS) return -1;
            continue;
        }

        // If we reach here, a valid packet was received
        ntp_request_successful = 1;
        ntp_time_sec_raw = ntohl(packet.tx_ts_sec);
       // printf("  NTP response received successfully.\n");

    } // End of while loop (attempts)

    if (!ntp_request_successful) {
        fprintf(stderr, "Failed to get NTP time after %d attempts.\n", MAX_NTP_ATTEMPTS);
        return -1;
    }

    // 6. Convert NTP timestamp to Unix timestamp
    time_t unix_time_sec = ntp_time_sec_raw - NTP_TIMESTAMP_DELTA;

    char time_buf[100];
    struct tm ptm_utc; // Use a local struct for gmtime_r to write into
    if (gmtime_r(&unix_time_sec, &ptm_utc) == NULL) {
        perror("ERROR gmtime_r failed converting NTP time");
        return -1; // Serious error
    }
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S UTC", &ptm_utc);
   // printf("NTP time (Unix epoch): %s (%ld seconds)\n", time_buf, (long)unix_time_sec);

    // 7. Set system clock (software clock) - Requires root privileges
    struct timeval tv_system;
    tv_system.tv_sec = unix_time_sec;
    tv_system.tv_usec = 0; // Only second precision from basic NTP
    if (settimeofday(&tv_system, NULL) < 0) {
        perror("ERROR settimeofday failed (Are you root?)");
        // Don't return -1 here, still try to set RTC if the user wants,
        // but acknowledge the error in setting system time.
    } else {
        printf("System time set successfully.\n");
    }

    // 8. Set hardware clock (RTC) - Requires root privileges
    int rtc_fd = open(rtc_device_path, O_RDWR);
    if (rtc_fd < 0) {
        perror("ERROR opening RTC device (Are you root or device path incorrect?)");
        fprintf(stderr, "RTC device path tried: %s\n", rtc_device_path);
        return -1; // If RTC cannot be opened, consider it a final failure
    }

    struct rtc_time rt_kernel; // Variable name to avoid confusion
    // struct tm ptm_utc was already filled by gmtime_r above
    rt_kernel.tm_sec  = ptm_utc.tm_sec;
    rt_kernel.tm_min  = ptm_utc.tm_min;
    rt_kernel.tm_hour = ptm_utc.tm_hour;
    rt_kernel.tm_mday = ptm_utc.tm_mday;
    rt_kernel.tm_mon  = ptm_utc.tm_mon;       // 0-11
    rt_kernel.tm_year = ptm_utc.tm_year;     // years since 1900
    rt_kernel.tm_wday = ptm_utc.tm_wday;     // 0-6, Sunday = 0
    rt_kernel.tm_yday = ptm_utc.tm_yday;     // 0-365
    rt_kernel.tm_isdst = ptm_utc.tm_isdst;   // daylight saving flag

    if (ioctl(rtc_fd, RTC_SET_TIME, &rt_kernel) < 0) {
        perror("ERROR ioctl RTC_SET_TIME failed (Are you root?)");
        close(rtc_fd);
        return -1;
    }

    close(rtc_fd);
    printf("RTC time set successfully to: %s\n", time_buf);

    return 0; // Overall success
}
