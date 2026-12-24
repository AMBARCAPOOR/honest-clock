// Finds sentences that count their own letters. Sallows-style autogram search by randomised iteration.
// State = a guess of the count for each letter that can appear in number words; replace each by the true count until it bites its own tail.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
static const char*ONE[]={"zero","one","two","three","four","five","six","seven","eight","nine","ten","eleven","twelve","thirteen","fourteen","fifteen","sixteen","seventeen","eighteen","nineteen"};
static const char*TEN[]={"","","twenty","thirty","forty","fifty","sixty","seventy","eighty","ninety"};
static char*word(int n,char*b){if(n<20)strcpy(b,ONE[n]);else if(n%10)sprintf(b,"%s-%s",TEN[n/10],ONE[n%10]);else strcpy(b,TEN[n/10]);return b;}
typedef union{uint8_t b[32];uint64_t q[4];}V;
static V W[100];static uint64_t s0,s1;
static inline uint64_t rn(){uint64_t a=s0,b=s1;s0=b;a^=a<<23;s1=a^b^(a>>17)^(b>>26);return s1+b;}
int main(int c,char**v){ // args: seconds seed ; stdin: one lead text per line, e.g. "this sentence contains"
  double lim=atof(v[1]);s0=strtoull(v[2],0,10)*0x9E3779B97F4A7C15ull+1;s1=s0^0xD1B54A32D192ED03ull;for(int i=0;i<20;i++)rn();
  for(int n=1;n<100;n++){char b[40];word(n,b);memset(&W[n],0,32);for(char*p=b;*p;p++)if(*p>='a')W[n].b[*p-'a']++;if(n>1)W[n].b['s'-'a']++;}
  enum{ML=70000};static int gid[ML];static int gs[2000],ge[2000],un[2000],nu=0;int SL=c>3?atoi(v[3]):20000,want=c>4?atoi(v[4]):1;static int got[2000];static char L[ML][160];int nl=0;char bf[400];while(nl<ML&&fgets(bf,400,stdin)){bf[strcspn(bf,"\n")]=0;char*b=strchr(bf,'|');if(!b)continue;gid[nl]=atoi(bf);strcpy(L[nl],b+1);if(!nl||gid[nl]!=gid[nl-1]){un[nu++]=gid[nl];gs[gid[nl]]=nl;}ge[gid[nl]]=nl+1;nl++;}
  static V base[ML];int crit[26],nc=0;V any;memset(&any,0,32);for(int n=1;n<100;n++)for(int i=0;i<26;i++)any.b[i]|=W[n].b[i];
  for(int i=0;i<26;i++)if(any.b[i])crit[nc++]=i;
  for(int k=0;k<nl;k++){V B;memset(&B,0,32);for(char*p=L[k];*p;p++){int x=*p|32;if(x>='a'&&x<='z')B.b[x-'a']++;}
    for(int i=0;i<26;i++)B.b[i]++;                       // every letter is named once
    B.b[0]++;B.b['n'-'a']++;B.b['d'-'a']++;             // "and" before the last one
    for(int i=0;i<26;i++)if(!any.b[i])for(int j=0;j<4;j++)B.q[j]+=W[B.b[i]].q[j]*0; // placeholder, handled below
    // letters that number words never use have fixed counts; but their own words add critical letters. 'd','a','n' settle here too
    V F=B;for(int i=0;i<26;i++)if(!any.b[i]){V w=W[B.b[i]];for(int j=0;j<4;j++)F.q[j]+=w.q[j];}
    base[k]=F;}
  time_t t0=time(0);uint64_t it=0;
  for(;;){if(!nu)return 0;int ui=rn()%nu,g=un[ui],k=gs[g]+rn()%(ge[g]-gs[g]);V B=base[k];V n;for(int i=0;i<nc;i++){int x=crit[i];n.b[x]=0;}
    // start near a plausible place
    for(int i=0;i<nc;i++){int x=crit[i];n.b[x]=B.b[x]+rn()%(x==4?20:x==18?14:x==19?12:8);if(n.b[x]>70)n.b[x]=70;}
    for(int st=0;st<SL;st++){V s=B;for(int i=0;i<nc;i++){const V*w=&W[n.b[crit[i]]];s.q[0]+=w->q[0];s.q[1]+=w->q[1];s.q[2]+=w->q[2];s.q[3]+=w->q[3];}
      int bad=0;uint64_t r=rn();
      for(int i=0;i<nc;i++){int x=crit[i];int d=s.b[x]!=n.b[x];bad+=d;if(d&&1)n.b[x]=s.b[x];}
      it++;
      if(!bad){printf("%d|%s|",g,L[k]);V T;for(int i=0;i<26;i++){int x=any.b[i]?n.b[i]:0;if(!any.b[i]){V Q;memset(&Q,0,32);for(char*p=L[k];*p;p++){int y=*p|32;if(y>='a'&&y<='z')Q.b[y-'a']++;}x=Q.b[i]+1+(i==0||i==3||i==13);}printf("%s%d",i?",":"",x);}printf("\n");fflush(stdout);if(++got[g]>=want)un[ui]=un[--nu];break;}
      if((it&0xffffff)==0&&time(0)-t0>lim){fprintf(stderr,"%.0f M steps\n",it/1e6);return 0;}
    }}
}
