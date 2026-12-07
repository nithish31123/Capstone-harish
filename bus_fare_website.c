/* Bus Fare & Passenger Summary - Linux C web server for Render
   Build: gcc -std=c11 -Wall -Wextra -O2 bus_fare_website.c -o bus_fare_website
   Run locally: PORT=8088 ./bus_fare_website
*/
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
typedef int SOCKET;
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define DEFAULT_PORT 8088
#define BUF 30000
#define PEOPLE 8
static const char *css="<style>*{box-sizing:border-box}body{margin:0;background:#f5f7fb;color:#17243b;font:15px/1.6 Arial,sans-serif}.wrap{max-width:1080px;margin:auto;padding:0 22px}header{background:white;border-bottom:1px solid #e3e9f2}.nav{height:70px;display:flex;align-items:center;justify-content:space-between}.brand{font-size:20px;font-weight:bold}.brand b{background:#2457d6;color:white;padding:8px 12px;border-radius:10px;margin-right:8px}nav a{color:#66758c;margin-left:20px;text-decoration:none}.hero{padding:65px 0;background:linear-gradient(120deg,#eaf1ff,#f8fbff)}.tag{color:#2457d6;font-size:12px;font-weight:bold;letter-spacing:1.4px;text-transform:uppercase}h1{font-size:clamp(34px,5vw,52px);line-height:1.1;margin:12px 0}.muted{color:#66758c}.btn{display:inline-block;background:#2457d6;color:white;border:0;border-radius:9px;padding:12px 18px;font-weight:bold;text-decoration:none;cursor:pointer}.section{padding:48px 0}.section h2{font-size:29px;margin:5px 0}.grid{display:grid;grid-template-columns:repeat(3,1fr);gap:16px}.card,.calc{background:white;border:1px solid #e3e9f2;border-radius:15px;padding:22px}.card p{color:#66758c;margin:0}.calcgrid{display:grid;grid-template-columns:repeat(2,1fr);gap:13px}.person{border:1px solid #e3e9f2;padding:14px;border-radius:12px;background:#fff}.fields{display:grid;grid-template-columns:1fr 1fr;gap:9px}label{display:block;color:#66758c;font-size:12px;font-weight:bold;margin-bottom:5px}input,select{width:100%;padding:10px;border:1px solid #d8e0ec;border-radius:8px;font-size:14px}.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:12px;margin:20px 0}.stat{background:#f0f4fb;padding:16px;border-radius:10px}.stat small{display:block;color:#66758c}.stat strong{font-size:23px}table{width:100%;border-collapse:collapse;margin-top:12px}td,th{text-align:left;padding:11px;border-bottom:1px solid #e3e9f2}th{font-size:12px;color:#66758c}footer{background:#15243c;color:white;padding:25px 0;margin-top:25px}footer p{color:#b9c5d8;font-size:13px}@media(max-width:700px){.grid,.calcgrid,.stats{grid-template-columns:1fr}nav{display:none}.hero{padding:45px 0}}</style>";
static void sendall(SOCKET s,const char *p){int n=(int)strlen(p),i=0;while(i<n){int k=send(s,p+i,n-i,0);if(k<=0)break;i+=k;}}
static void reply(SOCKET s,const char *p,int status){char h[256];sprintf(h,"HTTP/1.1 %d %s\r\nContent-Type: text/html; charset=utf-8\r\nContent-Length: %u\r\nConnection: close\r\n\r\n",status,status==200?"OK":"Not Found",(unsigned)strlen(p));sendall(s,h);sendall(s,p);}
static void add(char *p,size_t cap,const char *s){size_t n=strlen(p);if(n<cap-1)strncat(p,s,cap-n-1);}
static void start(char *p,size_t cap,const char *title){snprintf(p,cap,"<!doctype html><html lang='en'><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>%s</title>%s</head><body><header><div class='wrap nav'><div class='brand'><b>B</b>BusFare Summary</div><nav><a href='/'>Home</a><a href='/#calculator'>Fare calculator</a><a href='/#about'>About</a></nav></div></header>",title,css);}
static void finish(char *p,size_t cap){add(p,cap,"<footer><div class='wrap'><b>BusFare Summary</b><p>C Programming Capstone Project - SIMATS Engineering</p></div></footer></body></html>");}
static void homepage(char *p,size_t cap){start(p,cap,"BusFare Summary");add(p,cap,"<section class='hero'><div class='wrap'><div class='tag'>C programming capstone project</div><h1>Bus fare calculations,<br>made simple.</h1><p class='muted'>Calculate fares by travel distance and passenger category, then view a clear passenger summary.</p><a class='btn' href='#calculator'>Open fare calculator</a></div></section><section class='section'><div class='wrap'><div class='tag'>Features</div><h2>Everything in one simple tool</h2><div class='grid'><article class='card'><h3>Distance-based fare</h3><p>Rs.10 for the first 2 km, plus Rs.1.50 for every extra km.</p></article><article class='card'><h3>Automatic concessions</h3><p>Child, student and senior fare concessions are applied automatically.</p></article><article class='card'><h3>Passenger summary</h3><p>View category counts, total collection and average fare.</p></article></div></div></section><section class='section' id='calculator' style='background:#edf2fa'><div class='wrap'><div class='tag'>Interactive calculator</div><h2>Enter passenger details</h2><p class='muted'>Up to 8 passengers. Leave unused rows blank.</p><form class='calc' method='POST' action='/calculate'><div class='calcgrid'>");
for(int i=1;i<=PEOPLE;i++){char b[600];snprintf(b,sizeof b,"<div class='person'><b>Passenger %d</b><div class='fields'><div><label>Distance (km)</label><input type='number' min='1' max='1000' name='km%d' placeholder='e.g. 10'></div><div><label>Passenger type</label><select name='type%d'><option value=''>Choose</option><option value='1'>Adult</option><option value='2'>Child</option><option value='3'>Student</option><option value='4'>Senior</option></select></div></div></div>",i,i,i);add(p,cap,b);}add(p,cap,"</div><p><button class='btn' type='submit'>Calculate fare and summary</button></p></form></div></section><section class='section' id='about'><div class='wrap'><div class='tag'>About the project</div><h2>Bus Fare and Passenger Summary</h2><p class='muted'>A C-based project to automate fare calculation and passenger summaries.</p><div class='card'><b>Project team</b><p>D. Jeevanandam (1921260187)</p><p>S. Harish Kumar (1921260298)</p><p>Guided by Surya Shanmugam</p><p>SIMATS Engineering - Saveetha Institute of Medical and Technical Sciences</p></div></div></section>");finish(p,cap);}
static void decode(char *s){char *r=s,*w=s;while(*r){if(*r=='+'){*w++=' ';r++;}else if(*r=='%'&&isxdigit((unsigned char)r[1])&&isxdigit((unsigned char)r[2])){char t[3]={r[1],r[2],0};*w++=(char)strtol(t,NULL,16);r+=3;}else *w++=*r++;}*w=0;}
static int value(const char *body,const char *key,char *out,size_t cap){char copy[BUF],*tok;snprintf(copy,sizeof copy,"%s",body);tok=strtok(copy,"&");while(tok){char *eq=strchr(tok,'=');if(eq){*eq++=0;decode(tok);decode(eq);if(!strcmp(tok,key)){snprintf(out,cap,"%s",eq);return 1;}}tok=strtok(NULL,"&");}return 0;}
static int validnum(const char *s,int *v){char *e;long x;if(!s||!*s)return 0;x=strtol(s,&e,10);if(*e||x<1||x>1000)return 0;*v=(int)x;return 1;}
static void result(char *p,size_t cap,const char *body){int counts[5]={0},kms[PEOPLE],types[PEOPLE],n=0;float fares[PEOPLE],total=0;char key[24],v[64],b[512];const char *names[]={"","Adult","Child","Student","Senior"};for(int i=0;i<PEOPLE;i++){int km=0;snprintf(key,sizeof key,"km%d",i+1);v[0]=0;value(body,key,v,sizeof v);int ok=validnum(v,&km);snprintf(key,sizeof key,"type%d",i+1);v[0]=0;value(body,key,v,sizeof v);int t=atoi(v);if(!ok&&t==0)continue;if(!ok||t<1||t>4)continue;kms[n]=km;types[n]=t;float f=10.0f;if(km>2)f+=(km-2)*1.5f;if(t==2)f*=.5f;else if(t==3)f*=.75f;else if(t==4)f*=.60f;fares[n]=f;total+=f;counts[t]++;n++;}start(p,cap,"Passenger fare summary");add(p,cap,"<main class='section'><div class='wrap'><div class='tag'>Calculation result</div><h2>Passenger summary</h2>");if(!n)add(p,cap,"<div class='card'>No valid passenger details. Enter a distance from 1 to 1000 km and select a passenger type. <a href='/'>Go back</a></div>");else{snprintf(b,sizeof b,"<div class='stats'><div class='stat'><small>Total passengers</small><strong>%d</strong></div><div class='stat'><small>Total collection</small><strong>Rs. %.2f</strong></div><div class='stat'><small>Average fare</small><strong>Rs. %.2f</strong></div></div><div class='card'><h3>Passenger-wise details</h3><table><tr><th>#</th><th>Distance</th><th>Type</th><th>Fare</th></tr>",n,total,total/n);add(p,cap,b);for(int i=0;i<n;i++){snprintf(b,sizeof b,"<tr><td>%d</td><td>%d km</td><td>%s</td><td>Rs. %.2f</td></tr>",i+1,kms[i],names[types[i]],fares[i]);add(p,cap,b);}snprintf(b,sizeof b,"</table><h3>Category-wise count</h3><p>Adult: %d &nbsp; Child: %d &nbsp; Student: %d &nbsp; Senior: %d</p></div><p><a class='btn' href='/'>Calculate another trip</a></p>",counts[1],counts[2],counts[3],counts[4]);add(p,cap,b);}add(p,cap,"</div></main>");finish(p,cap);}
int main(void){
    int server, client;
    struct sockaddr_in addr;
    char req[BUF], body[BUF], page[BUF];
    const char *port_env = getenv("PORT");
    int port = (port_env && *port_env) ? atoi(port_env) : DEFAULT_PORT;
    int opt = 1;

    if (port < 1 || port > 65535) {
        fprintf(stderr, "Invalid PORT value\n");
        return 1;
    }

    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) {
        perror("socket");
        return 1;
    }
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons((unsigned short)port);

    if (bind(server, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(server);
        return 1;
    }
    if (listen(server, 16) < 0) {
        perror("listen");
        close(server);
        return 1;
    }

    printf("Website running at http://0.0.0.0:%d\n", port);
    fflush(stdout);

    for (;;) {
        ssize_t got;
        client = accept(server, NULL, NULL);
        if (client < 0) {
            if (errno == EINTR) continue;
            perror("accept");
            continue;
        }

        got = recv(client, req, sizeof(req) - 1, 0);
        if (got <= 0) {
            close(client);
            continue;
        }
        req[got] = 0;

        if (!strncmp(req, "GET / ", 6) || !strncmp(req, "GET /index", 10)) {
            homepage(page, sizeof(page));
            reply(client, page, 200);
        } else if (!strncmp(req, "POST /calculate ", 16)) {
            char *sep = strstr(req, "\r\n\r\n");
            if (!sep) {
                homepage(page, sizeof(page));
                reply(client, page, 200);
            } else {
                size_t head, have, expected;
                char *cl;
                sep += 4;
                head = (size_t)(sep - req);
                have = (size_t)got - head;
                expected = have;
                cl = strstr(req, "Content-Length:");
                if (cl) {
                    long content_length = strtol(cl + 15, NULL, 10);
                    if (content_length >= 0 && content_length < (long)(BUF - head))
                        expected = (size_t)content_length;
                }
                while (have < expected && head + have < sizeof(req) - 1) {
                    ssize_t k = recv(client, req + head + have,
                                     expected - have, 0);
                    if (k <= 0) break;
                    have += (size_t)k;
                }
                req[head + have] = 0;
                snprintf(body, sizeof(body), "%s", sep);
                result(page, sizeof(page), body);
                reply(client, page, 200);
            }
        } else {
            reply(client, "<html><body><h1>404 - Not found</h1><a href='/'>Home</a></body></html>", 404);
        }
        close(client);
    }
    close(server);
    return 0;
}
