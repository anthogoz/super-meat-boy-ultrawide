// Super Meat Boy (Steam 1.2.5) - Hor+ ultrawide. Patches memory only; the exe on disk is never modified.
#define COBJMACROS
#define CINTERFACE
#include <windows.h>
#include <d3d9.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#define LOG(...) ((void)0)
static DWORD base;
#define VA(a) ((BYTE*)(base+(a)-0x400000))
#define R169 (16.0f/9.0f)
static const DWORD aspect[]={0x681C80,0x46243F,0x462AE4};           // 16/9 constants (float)
static const DWORD half426[]={0x461119,0x46125D,0x461346,0x4616D5,0x464499,0x464632,0x4A02A4,0x4A03A4,0x4AAA29,0x4AD67E,0x4AEBC3,0x4C6D73,
 0x4C6EBF,0x4C6FC0,0x4C7412,0x4C755F,0x4C805A,0x4C819C,0x4D0758,0x4D08D8,0x4D0C90,0x4D0E5A,0x512E6F,0x512F73}; // mov [esp+n],+426.5 then -426.5
static const DWORD stage853[]={0x463FA3,0x463FB9};                    // cutscene stage width (853.0)
static float cur=R169;
static void put(DWORD a,const void*d,int n){DWORD p;BYTE*t=VA(a);if(VirtualProtect(t,n,PAGE_EXECUTE_READWRITE,&p)){memcpy(t,d,n);VirtualProtect(t,n,p,&p);FlushInstructionCache(GetCurrentProcess(),t,n);}}
static int immAt(DWORD a,DWORD v){int i;for(i=2;i<9;i++)if(*(DWORD*)VA(a+i)==v)return i;return 0;}
static BYTE offp[32],offn[32];static DWORD negAt[32];
static int Check(void){int i;if(*(DWORD*)VA(0x685440)!=0xBEF5C28F||*(DWORD*)VA(0x681C88)!=0x43D54000)return 0;for(i=0;i<3;i++)if(*(DWORD*)VA(aspect[i])!=0x3FE38E39)return 0;
 for(i=0;i<2;i++)if(*(DWORD*)VA(stage853[i])!=0x44554000)return 0;
 for(i=0;i<24;i++){DWORD a=half426[i];int j;offp[i]=(BYTE)immAt(a,0x43D54000);if(!offp[i])return 0;for(j=offp[i]+4;j<offp[i]+12;j++)if(*(DWORD*)VA(a+j)==0xC3D54000)break;if(j==offp[i]+12)return 0;negAt[i]=a+j;}return 1;}
static void Apply(float r){int i;float h=426.5f*r/R169,n=-h,s=2*h,v=-0.48f*R169/r;put(0x685440,&v,4);put(0x681C88,&h,4); // version text, editor cursor
 for(i=0;i<2;i++)put(stage853[i],&s,4);for(i=0;i<3;i++)put(aspect[i],&r,4);for(i=0;i<24;i++){put(half426[i]+offp[i],&h,4);put(negAt[i],&n,4);}cur=r;LOG("ratio -> %f half width %f",r,h);}
// Called every time the game is about to compute its viewport.
static void __cdecl Update(void){BYTE*w=*(BYTE**)VA(0x711DD8);float r;WORD x,y;if(!w)return;x=*(WORD*)(w+0xC);y=*(WORD*)(w+0xE);if(!y)return;r=(float)x/(float)y;if(r<R169*1.005f)r=R169;if(r!=cur)Apply(r);}
static DWORD back1,back2;
static __declspec(naked) void Hook1(void){__asm{pushad
 call Update
 popad
 push ebp
 mov ebp,esp
 sub esp,20h
 jmp back1}}
static __declspec(naked) void Hook2(void){__asm{pushad
 call Update
 popad
 push ebp
 mov ebp,esp
 sub esp,20h
 jmp back2}}
// --- side masks -------------------------------------------------------------
// menus, map, title and cutscenes are 16:9 artwork: they keep black side bars. Everything else (level, pause) uses the full width.
static int Boxed(int st){return st==3||st==9||st==10||st==12||st==13;}
static int levelBars; // smbwide.ini, LevelBars=1: also hide what lies past the edge of a level
static void Mask(void){IDirect3DDevice9*d;D3DVIEWPORT9 o,f;D3DRECT rc[2];int n=0,W,H,side,L=0,R=0,st;BYTE*win,*g,*cam,*lv,*q;
  if(cur==R169)return;q=*(BYTE**)VA(0x711148);win=*(BYTE**)VA(0x711DD8);g=*(BYTE**)VA(0x70A1A0);if(!q||!win||!g)return;d=*(IDirect3DDevice9**)q;if(!d)return;
 W=*(WORD*)(win+0xC);H=*(WORD*)(win+0xE);side=(W-(int)(H*R169+0.5f))/2;if(side<=0)return;st=*(int*)(g+0x18);
 if(Boxed(st))L=R=side;
 else if(levelBars&&(lv=*(BYTE**)(g+0x24))&&(cam=*(BYTE**)(g+0x20))){ // hide only what lies past the tile grid, never inside the 16:9 frame
  float half=(float)fabs(*(float*)(cam+0x108))*(float)tan(*(float*)(cam+0x130)*0.5f)*cur,cx=*(float*)(cam+0x100),x0=*(float*)(lv+0x18),x1=x0+*(WORD*)(lv+0x20)*20.0f;
  if(half>1.0f&&x1>x0&&*(float*)(cam+0x138)==cur){float k=W/(2*half);L=(int)ceil((x0-(cx-half))*k);R=(int)ceil(((cx+half)-x1)*k);if(L>side)L=side;if(R>side)R=side;}}
 if(L>0){rc[n].x1=0;rc[n].y1=0;rc[n].x2=L;rc[n].y2=H;n++;}if(R>0){rc[n].x1=W-R;rc[n].y1=0;rc[n].x2=W;rc[n].y2=H;n++;}
 if(!n)return;IDirect3DDevice9_GetViewport(d,&o);f.X=f.Y=0;f.Width=W;f.Height=H;f.MinZ=0;f.MaxZ=1;IDirect3DDevice9_SetViewport(d,&f);IDirect3DDevice9_Clear(d,n,rc,D3DCLEAR_TARGET,0xFF000000,1.0f,0);IDirect3DDevice9_SetViewport(d,&o);}
// Sprites drawn by the 2D interface during a level that already span the whole 16:9 frame (loading screen, pause bars,
// level-name banner) are widened to the real frame. Text and everything narrower is left alone.
static int masked;
typedef void(__fastcall*LeafFn)(BYTE*,void*,float,void*,void*,void*);typedef void(__fastcall*BoundsFn)(BYTE*,void*,float,float*,float*);
static LeafFn leafOrig;
typedef float*(__fastcall*MatFn)(BYTE*,void*,int);  // engine accessor: 0 local, 1 parents, 2 view, 3 projection; marks the matrix dirty
static void mul4(float*o,const float*a,const float*b){int i,j;for(i=0;i<4;i++)for(j=0;j<4;j++)o[i*4+j]=a[i*4]*b[j]+a[i*4+1]*b[4+j]+a[i*4+2]*b[8+j]+a[i*4+3]*b[12+j];}
static void scaleX(BYTE*r,float k){float*p=((MatFn)VA(0x4F2690))(r,0,3);p[0]*=k;p[1]*=k;p[2]*=k;p[3]*=k;}
static void moveX(BYTE*r,float d){((MatFn)VA(0x4F2690))(r,0,3)[3]+=d;}
static struct{BYTE*s;float y0,y1;}strip[16];static int nstrip,nold; // strips of the previous frame, then of this one: edge pieces may be drawn before their strip
static void __fastcall LeafDraw(BYTE*self,void*edx,float t,void*a,void*b,void*c){BYTE*r=*(BYTE**)VA(0x70B590),*g=*(BYTE**)VA(0x70A1A0);float*P=(float*)(r+0xC0),A[16],B[16],mn[2],mx[2],x0=9,x1=-9,y0=9,y1=-9,cx,cy,k=cur/R169,lim=0.93f/k;int i;
 if(cur!=R169&&g&&!Boxed(*(int*)(g+0x18))&&P[15]==1.0f&&P[14]==0.0f){mn[0]=mn[1]=1e8f;mx[0]=mx[1]=-1e8f;(*(BoundsFn**)self)[2](self,0,t,mn,mx);
  mul4(A,(float*)(r+0x80),(float*)(r+0x40));mul4(B,A,(float*)r);mul4(A,P,B);
  for(i=0;i<4;i++){float x=A[0]*(i&1?mx[0]:mn[0])+A[1]*(i&2?mx[1]:mn[1])+A[3];float y=A[4]*(i&1?mx[0]:mn[0])+A[5]*(i&2?mx[1]:mn[1])+A[7];if(x<x0)x0=x;if(x>x1)x1=x;if(y<y0)y0=y;if(y>y1)y1=y;}
  // touches at least one side of the 16:9 frame, spans half of it or more, and is a stretched plain strip (not a zooming drawing)
  cx=(float)sqrt(B[0]*B[0]+B[4]*B[4]);cy=(float)sqrt(B[1]*B[1]+B[5]*B[5]);
  if(fabs(cx-cy)>0.05f*(cx+cy)){
   if((x0<=-lim||x1>=lim)&&x1-x0>=1.0f/k){if(x0>-1.0f||x1<1.0f){if(!masked){Mask();masked=1;}if(nstrip<16&&y1-y0<1.2f){strip[nstrip].s=self;strip[nstrip].y0=y0;strip[nstrip++].y1=y1;}
     scaleX(r,k);leafOrig(self,0,t,a,b,c);scaleX(r,1/k);return;}}
   else if(y1-y0<0.4f)for(i=0;i<nstrip;i++)if(strip[i].s==self&&((y0<strip[i].y0&&y1>strip[i].y0)||(y0<strip[i].y1&&y1>strip[i].y1))){
     // torn-edge piece of a widened strip: repeat the 16:9 pattern once on each side
     float d=2/k,sv[16];int q;memcpy(sv,r,64);leafOrig(self,0,t,a,b,c); // the engine does not restore the local matrix, so put it back before each repeat
     for(q=-1;q<=1;q+=2)if(q<0?x1-d>-1.0f:x0+d<1.0f){memcpy(((MatFn)VA(0x4F2690))(r,0,0),sv,64);moveX(r,q*d);leafOrig(self,0,t,a,b,c);moveX(r,-q*d);}
     return;}}}
 leafOrig(self,0,t,a,b,c);}
// --- terrain past the original frame --------------------------------------------------------------
// A tile layer is one ready-made mesh. Where a row of terrain was cut by the 16:9 frame and stops before the edge of the
// wider one, the same mesh is drawn again shifted by whole tiles, clipped to the empty strip: the outermost tile repeats.
// Drawing only: the grid (which also serves for collisions) is read, never written.
static int extend=1; // smbwide.ini, ExtendTerrain=0 turns this off
typedef void(__fastcall*MeshFn)(BYTE*,void*,void*,int);
static int litOk,lightN;static RECT lightR[256]; // what the light picture may cover, set while the main layer is drawn
static float M[16];static short src[2][1024],from[2][1024];static int rows,cols;static float gx,gy; // view of the tile plane; per side and row, the column to repeat (or -1) and the row it is taken from
// first pixel at or after an edge: Direct3D 9 puts pixel centres on whole numbers
static int SX(float x,int W){return (int)ceil(((M[0]*x+M[3])/M[15]+1)*0.5f*W-0.001f);}
static int SY(float y,int H){return (int)ceil((1-(M[5]*y+M[7])/M[15])*0.5f*H-0.001f);}
static const BYTE*tile(const BYTE*grid,int x,int y){return grid+((size_t)y*cols+x)*4;}
static int Edges(BYTE*r,const BYTE*grid,int layer){BYTE*g=*(BYTE**)VA(0x70A1A0),*lv=*(BYTE**)(g+0x24),*cam=*(BYTE**)(g+0x20);float A[16],b0,b2,h16,e16;int side,y,n=0;
 if(!lv||!cam||!grid)return 0;cols=*(WORD*)(lv+0x20);rows=*(WORD*)(lv+0x22);if(cols<2||rows<1||rows>1024)return 0;
 mul4(A,(float*)(r+0x80),(float*)(r+0x40));mul4(M,(float*)(r+0xC0),A);
 if(!(M[15]>1.0f)||fabs(M[1])>1e-3f*fabs(M[0])||fabs(M[4])>1e-3f*fabs(M[5])||M[0]<=0||M[5]<=0||fabs(M[12])>1e-4f||fabs(M[13])>1e-4f)return 0; // rotated or unusual view: leave as is
 gx=*(float*)(lv+0x18);gy=*(float*)(lv+0x1C);b0=*(float*)(lv+0x1D38);b2=*(float*)(lv+0x1D40);h16=(float)fabs(*(float*)(cam+0xCE8))*(float)tan(*(float*)(cam+0x130)*0.5f)*R169;
 for(side=0;side<2;side++){int dir=side?1:-1;e16=b2-b0>=2*h16?(side?b2:b0):(b0+b2)*0.5f+dir*h16;
  #define CUT(c) (side?gx+20.0f*((c)+1)>e16-10.0f:gx+20.0f*(c)<e16+10.0f) /* half a tile of tolerance */
  #define FULL(c,y) ((c)>=0&&(c)<cols&&*tile(grid,c,y)&&!(*(WORD*)(tile(grid,c,y)+2)>>2&3)) /* a square tile, not a slope */
  for(y=0;y<rows;y++){int c=side?cols-1:0,in,end;while(c>=0&&c<cols&&!*tile(grid,c,y))c-=dir;src[side][y]=-1;if(c<0||c>=cols||!CUT(c))continue;
   end=c!=(side?cols-1:0);in=layer==0&&FULL(c-dir,y)&&CUT(c-dir);
   if(!FULL(c,y)){if(in)src[side][y]=(short)-(c+2);continue;} // slope: decided below
   if(in&&end&&*tile(grid,c,y)!=*tile(grid,c-dir,y))c-=dir;   // the ground ends with a border tile: carry on from the plain one before it
   src[side][y]=(short)c;}
  for(y=rows-1;y>=0;y--)if(src[side][y]<-1)src[side][y]=y+1<rows&&src[side][y+1]>=0?(short)(-src[side][y]-2-dir):-1; // a slope under repeated ground is filled, otherwise it stays the end of the ground
  for(y=0;y<rows;y++){int c=src[side][y],k,q=y;from[side][y]=(short)y;if(c<0)continue;
   if(c-dir>=0&&c-dir<cols&&*tile(grid,c,y)!=*tile(grid,c-dir,y)){ // a one-off tile, not a run
    if(layer==2||(layer==1&&c!=(side?cols-1:0))){from[side][y]=-1;continue;} // end piece of a background shape, or a single ornament
    if((layer==0&&c!=(side?cols-1:0))||(y>0&&y<rows-1&&*tile(grid,c,y-1)&&*tile(grid,c,y+1)))for(k=1;k<rows&&q==y;k++){int j;for(j=-k;j<=k&&q==y;j+=2*k){int z=y+j;const BYTE*a; // border tile, or inside the ground: take the nearest plain row
      if(z>=0&&z<rows&&src[side][z]==c){a=tile(grid,c,z);if(*a==*tile(grid,c-dir,z)&&!(*(WORD*)(a+2)>>2&3)&&z>0&&z<rows-1&&*tile(grid,c,z-1)&&*tile(grid,c,z+1))q=z;}}}
    from[side][y]=(short)q;}}
  for(y=0;y<rows;y++)if(from[side][y]<0)src[side][y]=-1;else if(src[side][y]>=0)n++;}
 return n;}
static void Extend(IDirect3DDevice9*d,BYTE*r,void*mesh,int arg,int W,int H){int side,y,y0,k,j,on=0;float px=2*M[15]/(M[0]*W),step=20.0f-2*px; // src and from are ready; copies overlap by two pixels so that no gap shows between them
 for(side=0;side<2;side++){int dir=side?1:-1;for(y0=0;y0<rows;y0=y){float end;int t,b,s=src[side][y0],v=y0-from[side][y0];for(y=y0+1;y<rows&&src[side][y]==s&&y-from[side][y]==v;y++);if(s<0)continue;
   t=SY(gy+20.0f*y,H);b=SY(gy+20.0f*y0,H);if(t<0)t=0;if(b>H)b=H;if(b<=t)continue;end=gx+20.0f*(s+side);
   for(k=1;k<64;k++){RECT c;int p=SX(end+dir*(step*(k-1)-px),W),q=SX(end+dir*(step*k-px),W);if(side?p>=W:p<=0)break;c.left=side?p:q;c.right=side?q:p;c.top=t;c.bottom=b;if(c.left<0)c.left=0;if(c.right>W)c.right=W;if(c.right<=c.left)continue;
    if(!on){IDirect3DDevice9_SetRenderState(d,D3DRS_SCISSORTESTENABLE,TRUE);on=1;}
    // taken from another row: upper half moved up by a pixel, lower half down by one, so that the outermost pixel rows never show the row next to the source
    for(j=0;j<2;j++){float*m;RECT z=c;int mid=v?(t+b)/2:b;if(j)z.top=mid;else z.bottom=mid;if(z.bottom<=z.top)continue;IDirect3DDevice9_SetScissorRect(d,&z);
     m=((MatFn)VA(0x4F2690))(r,0,0);m[3]=dir*step*k;m[7]=v?20.0f*v+(j?-px:px):0;((MeshFn)VA(0x4F2390))(r,0,mesh,arg);}}}}
 if(on){float*m=((MatFn)VA(0x4F2690))(r,0,0);m[3]=m[7]=0;IDirect3DDevice9_SetRenderState(d,D3DRS_SCISSORTESTENABLE,FALSE);}}
static void LightRects(int W,int H){int y,y0,t,b,last=H,in=2+H/240;lightN=0; // stops a few pixels inside the real terrain, where there is no light anyway; rows go upwards, screen rows downwards
 for(y0=0;y0<rows&&lightN<250;y0=y){int l=src[0][y0],q=src[1][y0];RECT*c=&lightR[lightN];for(y=y0+1;y<rows&&src[0][y]==l&&src[1][y]==q;y++);
  b=SY(gy+20.0f*y0,H);t=SY(gy+20.0f*y,H);if(y0==0)b=H;if(y>=rows)t=0;if(b>last)b=last;if(t<0)t=0;if(b<=t)continue;last=t;
  c->left=l<0?0:SX(gx+20.0f*l,W)+in;c->right=q<0?W:SX(gx+20.0f*(q+1),W)-in;c->top=t;c->bottom=b;if(c->left<0)c->left=0;if(c->right>W)c->right=W;if(c->right>c->left)lightN++;}}
static IDirect3DDevice9*Wide(int*W,int*H){BYTE*g=*(BYTE**)VA(0x70A1A0),*win=*(BYTE**)VA(0x711DD8),*q=*(BYTE**)VA(0x711148);if(!extend||cur==R169||!g||!win||!q||Boxed(*(int*)(g+0x18)))return 0;*W=*(WORD*)(win+0xC);*H=*(WORD*)(win+0xE);return *(IDirect3DDevice9**)q;}
static void __cdecl TileMesh(BYTE*r,void*mesh,int arg,BYTE*lay){int W,H,k,n;IDirect3DDevice9*d;BYTE*lv;((MeshFn)VA(0x4F2390))(r,0,mesh,arg);
 if((d=Wide(&W,&H))!=0&&*(DWORD*)lay==(DWORD)VA(0x69366C)&&(lv=*(BYTE**)(lay+0x384))==*(BYTE**)(*(BYTE**)VA(0x70A1A0)+0x24)&&lv){
  for(k=0;k<3&&*(BYTE**)(lay+0x390)!=((BYTE**)lv)[k];k++);if(k==3)return;n=Edges(r,((BYTE**)lv)[k],k);if(n)Extend(d,r,mesh,arg,W,H);
  if(!k){lightN=0;if(n)LightRects(W,H);litOk=1;}}}
// The light picture is laid over the whole screen. Terrain blocks it, so it must skip the added terrain of the main layer too.
typedef void(__fastcall*LightFn)(BYTE*);
static void __fastcall Light(BYTE*self){LightFn f=(LightFn)VA(0x468610);int W,H,y;IDirect3DDevice9*d=litOk?Wide(&W,&H):0;litOk=0;
 if(!d||!lightN){f(self);return;}
 IDirect3DDevice9_SetRenderState(d,D3DRS_SCISSORTESTENABLE,TRUE);
 for(y=0;y<lightN;y++){IDirect3DDevice9_SetScissorRect(d,&lightR[y]);f(self);}
 IDirect3DDevice9_SetRenderState(d,D3DRS_SCISSORTESTENABLE,FALSE);}
// replaces one call inside the baked tile layer routine; ebx still holds the layer there
static __declspec(naked) void Hook7(void){__asm{push ebx
 push dword ptr [esp+0Ch]
 push dword ptr [esp+0Ch]
 push ecx
 call TileMesh
 add esp,16
 ret 8}}
static void __cdecl NewFrame(void){int i;masked=0;nstrip-=nold;for(i=0;i<nstrip;i++)strip[i]=strip[i+nold];if(nstrip>8)nstrip=8;nold=nstrip;}
static void __cdecl FrameEnd(void){if(!masked)Mask();}
static DWORD back6,present;
static __declspec(naked) void Hook6(void){__asm{pushad
 call NewFrame
 popad
 mov eax,present
 mov eax,[eax]
 jmp back6}}
static DWORD back3,back4,devpp;
static __declspec(naked) void Hook3(void){__asm{pushad
 call FrameEnd
 popad
 mov eax,devpp
 mov eax,[eax]
 jmp back3}}
static __declspec(naked) void Hook4(void){__asm{pushad
 call Update
 popad
 push ebp
 mov ebp,esp
 push esi
 push edi
 jmp back4}}
static void jump(DWORD a,void*f,int n){BYTE b[6]={0xE9,0,0,0,0,0x90};*(DWORD*)(b+1)=(DWORD)f-(DWORD)VA(a)-5;put(a,b,n);}
// Every hooked spot must hold exactly the code of the supported exe. Checked before anything is changed: all or nothing.
static int CheckHooks(void){static const BYTE view[6]={0x55,0x8B,0xEC,0x83,0xEC,0x20},upd[5]={0x55,0x8B,0xEC,0x56,0x57};
 return !memcmp(VA(0x628470),view,6)&&!memcmp(VA(0x628530),view,6)&&!memcmp(VA(0x463F40),upd,5)
  &&*VA(0x628880)==0xA1&&*(DWORD*)VA(0x628881)==(DWORD)VA(0x711148)&&*VA(0x6288A0)==0xA1&&*(DWORD*)VA(0x6288A1)==(DWORD)VA(0x70ACB4)
  &&*(DWORD*)VA(0x692BCC)==(DWORD)VA(0x5034C0)&&*(DWORD*)VA(0x692BD0)==(DWORD)VA(0x501100)
  &&*(DWORD*)VA(0x67FA14)==(DWORD)VA(0x468610)&&*VA(0x492104)==0xE8&&*(DWORD*)VA(0x492105)==0x4F2390-0x492109;}
void Mod_Init(HMODULE h){char ini[MAX_PATH+16];DWORD leaf=(DWORD)LeafDraw;int n=GetModuleFileNameA(h,ini,MAX_PATH);while(n>0&&ini[n-1]!='\\')n--;strcpy(ini+n,"smbwide.ini");levelBars=GetPrivateProfileIntA("smbwide","LevelBars",0,ini);extend=!levelBars&&GetPrivateProfileIntA("smbwide","ExtendTerrain",1,ini);
 base=(DWORD)GetModuleHandleA(0);
 if(!Check()||!CheckHooks()){LOG("unknown exe, mod disabled");return;}
 back1=(DWORD)VA(0x628476);back2=(DWORD)VA(0x628536);back3=(DWORD)VA(0x628885);back4=(DWORD)VA(0x463F45);back6=(DWORD)VA(0x6288A5);
 devpp=(DWORD)VA(0x711148);present=(DWORD)VA(0x70ACB4);leafOrig=(LeafFn)VA(0x5034C0);
 // Never put these calls inside LOG(): it compiles to nothing in the shipped build.
 jump(0x628470,Hook1,6);jump(0x628530,Hook2,6);jump(0x628880,Hook3,5);jump(0x463F40,Hook4,5);jump(0x6288A0,Hook6,5);put(0x692BCC,&leaf,4);
 {DWORD rel=(DWORD)Hook7-(DWORD)VA(0x492109);put(0x492105,&rel,4);rel=(DWORD)Light;put(0x67FA14,&rel,4);}
 LOG("all hooks installed");}
