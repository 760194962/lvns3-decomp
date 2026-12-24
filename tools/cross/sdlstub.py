"""Write an SDL.h with every SDL name that port/ uses and nothing behind it, for windowless builds.

  py tools/cross/sdlstub.py <SDL.h to write>      (from the repository root)
"""
import re,glob,sys
names=set()
for f in glob.glob('port/*.[ch]'): names|=set(re.findall(r'\b(?:SDL_[A-Za-z_0-9]+|SDLK_\w+|KMOD_\w+)',open(f,encoding='utf8').read()))
types={'SDL_Cursor','SDL_AudioDeviceID','SDL_AudioSpec','SDL_Event','SDL_GameController','SDL_GameControllerButton','SDL_Rect','SDL_Renderer','SDL_Scancode','SDL_Texture','SDL_Window','SDL_MAIN_HANDLED'}
spec={'SDL_HINT_RENDER_SCALE_QUALITY'}
consts=[n for n in sorted(names) if n not in types|spec and (n.isupper() or n.startswith(('SDLK_','SDL_SCANCODE')))]
funcs=[n for n in sorted(names) if n not in types|spec|set(consts)]
ptr={'SDL_CreateCursor':'SDL_Cursor*','SDL_CreateWindow':'SDL_Window*','SDL_CreateRenderer':'SDL_Renderer*','SDL_CreateTexture':'SDL_Texture*','SDL_GameControllerOpen':'SDL_GameController*','SDL_GameControllerGetJoystick':'void*','SDL_GetError':'const char*','SDL_GetScancodeName':'const char*','SDL_GetKeyboardState':'const Uint8*'}
o='''/* headless-only stub, test build */
#pragma once
#include <stdint.h>
typedef uint8_t Uint8; typedef int16_t Sint16; typedef uint16_t Uint16; typedef uint32_t Uint32; typedef int32_t Sint32; typedef uint64_t Uint64;
typedef int SDL_AudioDeviceID, SDL_GameControllerButton, SDL_Scancode;
typedef struct SDL_Window SDL_Window; typedef struct SDL_Cursor SDL_Cursor; typedef struct SDL_Renderer SDL_Renderer; typedef struct SDL_Texture SDL_Texture; typedef struct SDL_GameController SDL_GameController;
typedef struct {int x,y,w,h;} SDL_Rect;
typedef struct {int freq; Uint16 format; Uint8 channels, silence; Uint16 samples; Uint32 size; void (*callback)(void*,Uint8*,int); void *userdata;} SDL_AudioSpec;
typedef struct {Uint32 type; struct{int event,data1,data2;} window; struct{int x,y;Uint32 which;} motion; struct{int x,y,button;Uint32 which;} button; struct{float x,y;long long fingerId;} tfinger;
 struct{int repeat; struct{int sym,scancode,mod;} keysym;} key; struct{int button,which;} cbutton; struct{int which;} cdevice; struct{int y;} wheel;} SDL_Event;
#define SDLCALL
#define SDL_HINT_RENDER_SCALE_QUALITY "q"
#define AUDIO_S16SYS 0x8010
#define AUDIO_S16 0x8010
#define SDL_NUM_SCANCODES 512
#define SDL_CONTROLLER_BUTTON_MAX 21
'''
consts=[c for c in consts if c not in('SDL_NUM_SCANCODES','SDL_CONTROLLER_BUTTON_MAX')]
o+='enum { '+', '.join('%s=%d'%(c,i+1) for i,c in enumerate(consts))+' };\n'
for f in funcs:
    t=ptr.get(f,'int'); o+='static inline %s %s_(void){return 0;}\n#define %s(...) %s_()\n'%(t,f,f,f)
open(sys.argv[1],'w').write(o); print(len(consts),len(funcs))
