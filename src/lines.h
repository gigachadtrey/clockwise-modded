/* Everything the pets say. Edit freely: add a line to any list and rebuild.
 * Clockwise types with commas stuck inside words; Counterclockwise is lowercase and says "yams";
 * Mina is calm; Yottsu is a ball of sunshine.
 * \x2665 is a heart, \x00f1 = n with tilde, \x00e9 = e acute, \x00e1 = a acute, \x00bf / \x00a1 = upside-down ? / !
 */
#pragma once
#include <wchar.h>

typedef struct { const wchar_t *const *v; int n; } Lines;
#define LN(arr) { arr, (int)(sizeof(arr) / sizeof(arr[0])) }

/* ============================================================ Clockwise */
static const wchar_t *CW_IDLE[] = {
    L"h,,i", L"t,engo s,ue\x00f1o,,", L"w,hy am i on y,our s,creen", L"i'm j,ust a c,lock ;-;", L"n,obody n,otices m,e huh",
    L"d,on't a,sk me wh,at t,ime it is", L"\x00bfq,u\x00e9 h,aces?", L"b,ored,,", L"m,y b,ack h,urts", L"...", L"h,,ello?? a,nyone??",
    L"i n,eed a n,ap", L"i'm s,o t,ired", L"wh,o let m,e out h,ere", L"y,our d,esktop is m,essy", L"c,an i g,o h,ome n,ow",
    L"e,veryone ign,ores m,e HAHA", L"d,on't m,ind m,e", L"j,ust st,anding h,ere", L"q,u\x00e9 s,ue\x00f1o t,engo,,",
    L"i h,ear t,icking. o,h w,ait it's m,e", L"f,lat p,ack l,ife", L"t,ick. t,ock. ;-;", L"is th,at a sn,ack?",
    L"s,omeone p,et m,e,, ;-;", L"w,hy is e,veryone st,aring", L"t,hird wh,eel ag,ain HAHA", L"h,mm,,", L"i'm f,ine. pr,obably.",
    L"ugh,,", L"m,y h,ands n,ever m,ove ;-;", L"w,here's m,y w,ife", L"wh,ere d,id y,ottsu g,o", L"n,ice c,ursor",
    L"i c,ould f,all asl,eep r,ight h,ere", L"w,hat are y,ou w,orking on", L"o,ne m,ore m,inute th,en n,ap",
    L"is a,nyone t,here", L"my g,ears a,re s,tiff", L"i w,as b,uilt to t,ick n,ot t,his", L"s,omeone w,ind me up", L"w,hat d,ay is it e,ven", L"y,our w,ifi l,ooks t,ired", L"i m,iss my d,esk", L"do c,locks d,ream", L"i c,ounted to a t,housand. t,wice", L"my f,eet a,re n,umb", L"t,his w,indow is c,old", L"y,'all a,re l,oud", L"i n,eed c,offee a,nd i am a c,lock", L"w,ho m,oved t,he f,loor", L"is it l,unch y,et", L"i,'m t,hinking. d,on't w,atch", L"t,he c,ursor k,eeps f,ollowing me", L"o,ne m,ore t,ick t,hen i q,uit", L"i s,aw n,othing", L"my b,attery is e,motional", L"y,ou s,hould b,link m,ore", L"i,'ve b,een s,tanding h,ere f,orever", L"w,hy a,re t,here so m,any t,abs", L"q,ue a,burrido", L"q,uiero d,ormir", L"n,ot my p,roblem", L"t,ime f,lies. i d,on't", L"i c,ould u,se a c,hair", L"h,ello f,rom t,he b,ottom of t,he s,creen", L"i,'m r,unning f,ive m,inutes l,ate on p,urpose", L"s,omebody s,ay s,omething", L"f,ine. i,'ll t,alk to m,yself", L"g,ood t,alk", L"do y,ou e,ver c,lose t,hings",
    L"i h,ad a d,ream i w,as d,igital", L"s,omeone o,wes me a n,ap", L"is it s,till t,oday", L"i t,ick t,herefore i am", L"t,hat w,indow is j,udging me", L"my s,econd h,and is on s,trike", L"i s,hould g,et a h,obby", L"h,obbies t,ake t,ime. i am t,ime", L"qu,e calor", L"y,a no puedo", L"do y,ou h,ear t,hat. i,t's me", L"i,'d l,ike a r,efund on s,tanding", L"is a,nybody c,ounting b,esides me", L"i f,orgot w,hat i f,orgot", L"t,he t,askbar is my p,orch", L"we n,eed b,etter f,loors", L"i,'m o,ne t,ick f,rom c,rying" };
static const wchar_t *CW_CLICK[] = { L"h,ey!!", L"d,on't p,oke m,e", L"\x00bf\x00a1q,u\x00e9!?", L"ow,,", L"w,hat d,o y,ou w,ant ;-;",
    L"st,op it,,", L"wh,at", L"q,uit it", L"wh,at n,ow", L"i'm aw,ake i'm aw,ake", L"p,oke m,e ag,ain i d,are y,ou", L"o,uch?",
    L"y,es h,ello", L"c,an i h,elp y,ou ;-;",
    L"ay", L"t,hat's my f,ace", L"w,atch t,he g,lass", L"i f,elt t,hat", L"no t,ouching", L"w,hat d,id i do", L"a,re y,ou b,ored t,oo", L"q,ue q,uieres", L"e,asy e,asy", L"y,ou a,gain", L"h,ands o,ff",
    L"r,eally", L"n,ot t,he n,ose", L"ay ya" };
static const wchar_t *CW_DRAG[] = { L"p,ut m,e d,own", L"AAAA,,A", L"n,o n,o n,o", L"b,\x00e1j,ame!!", L"w,here are we g,oing",
    L"n,ot ag,ain", L"i'm g,onna b,e s,ick", L"w,hy d,o y,ou d,o th,is", L"o,kay th,is is f,ine", L"s,u\x00e9lt,ame!!",
    L"oh no n,ot t,his", L"i,'m d,izzy", L"s,et me d,own g,ently", L"b,ajame", L"my g,ears", L"w,here n,ow", L"i d,idn't a,gree to t,his", L"t,oo h,igh", L"y,ou o,we me",
    L"p,ut. me. d,own", L"t,his is a l,ot of up" };
static const wchar_t *CW_THROWN[] = { L"AAAAA,,A", L"WH,Y", L"n,ooo,,", L"i'm fl,ying ;-;", L"a,dios,,", L"n,OT AG,AIN",
    L"A,YUDA", L"N,OT T,HE F,ACE", L"i r,egret e,verything", L"w,eee. no. n,ot w,ee", L"t,ick t,ock S,PLAT" };
static const wchar_t *CW_LAND[] = { L"ow,,", L"r,ude,,", L"m,y h,ead,,", L"w,hy,,", L"o,w o,w o,w", L"m,y sp,ine", L"i h,ate th,is",
    L"c,ool. gr,eat.",
    L"c,runch", L"my g,lass", L"t,hat w,as r,ude", L"i,'m c,racked n,ow", L"ay mi e,spalda", L"z,ero s,tars", L"i,'ll w,alk n,ext t,ime",
    L"ay el p,iso", L"t,hat r,eset me" };
static const wchar_t *CW_GETUP[] = { L"i'm o,kay,,", L"...wh,o d,id th,at", L"i'll r,emember th,is", L"m,y c,lock f,ace is f,ine r,ight?",
    L"ow,,", L"n,ever ag,ain",
    L"s,till t,icking", L"i,'m f,ine. i,'m n,ot", L"w,ho k,eeps d,oing t,his", L"my p,ride h,urts", L"b,ack up. s,adly" };
static const wchar_t *CW_WAKE[] = { L"\x00bfq,u\x00e9?! i w,as s,leeping", L"h,uh?? wh,o", L"f,ive m,ore m,inutes,,", L"i w,asn't sl,eeping",
    L"i w,as d,reaming", L"no f,ive m,ore", L"is it m,orning", L"d,on't" };
static const wchar_t *CW_PET[] = { L"...th,anks", L"mm,,", L"o,kay th,at's n,ice", L"d,on't t,ell a,nyone", L"\x2665",
    L"o,k f,ine k,eep g,oing", L"i'm n,ot a c,at", L"th,is is n,ice ;-;", L"...m,ore",
    L"t,hat's n,ice", L"ok y,ou c,an s,tay", L"d,on't s,top y,et", L"i l,ike y,ou a l,ittle", L"g,racias", L"y,ou're w,arm",
    L"ok i f,orgive y,ou", L"k,eep t,hat up" };
static const wchar_t *CW_WAVE[] = { L"h,,i", L"h,,i h,i", L"y,o", L"h,ey",
    L"hi", L"oh. h,ey", L"q,ue o,nda" };
static const wchar_t *CW_HI[] = { L"ar,io", L"ar,io. i'm h,ere", L"h,,i. ar,io",
    L"i,'m b,ack", L"y,ou c,alled" };
static const wchar_t *CW_BYE[] = { L"ari,O", L"ari,O. b,ye", L"f,inally. ari,O",
    L"f,inally a n,ap", L"b,ye b,ye" };
static const wchar_t *CW_ZZZ[] = { L"z,,z,,Z", L"zz,,z",
    L"t,ick... z,zz", L"mm f,ive m,inutes" };
static const wchar_t *CW_WINDOW[] = { L"n,ice v,iew", L"i'm o,n y,our w,indow n,ow", L"d,on't cl,ose th,is", L"h,igh gr,ound",
    L"n,ice r,oof", L"i c,an s,ee e,verything", L"d,on't m,inimize me", L"is t,his w,indow i,mportant" };
static const wchar_t *CW_RIDE[] = { L"WH,OA", L"sl,ow d,own!!", L"wh,ere are w,e g,oing", L"i'm r,iding it ;-;",
    L"s,top s,haking it", L"i,'m w,indsick", L"h,old it s,till" };
static const wchar_t *CW_STARE[] = { L"wh,at are y,ou l,ooking at", L"...h,i?", L"y,ou're st,aring", L"i c,an s,ee y,our c,ursor",
    L"c,an i h,elp y,ou", L"t,hat's a l,ot of l,ooking", L"b,link a,lready" };
static const wchar_t *CW_HOP[] = { L"b,oing,,", L"wh,y am i j,umping", L"h,op.",
    L"up we go", L"w,hy d,id i do t,hat", L"h,up" };
static const wchar_t *CW_MORNING[] = { L"g,ood m,orning,, i g,uess", L"t,oo e,arly", L"m,orning ;-;",
    L"b,uenos d,ias i g,uess", L"t,he s,un is t,oo l,oud", L"c,offee f,irst" };
static const wchar_t *CW_NIGHT[] = { L"it's l,ate. g,o to sl,eep", L"y,ou're st,ill u,p?", L"i'm t,ired a,nd it's n,ight",
    L"i,t's b,edtime", L"t,urn t,he s,creen d,own", L"we s,hould s,leep" };
static const wchar_t *CW_COMFORT[] = { L"y,ou o,kay?", L"h,ey. y,ou al,ive?", L"th,at l,ooked b,ad",
    L"b,reathe. y,ou're ok", L"t,hat f,all w,as b,ad", L"w,ant a h,and" };
static const wchar_t *CW_TAG[] = { L"t,ag. y,ou're it", L"t,ag,,",
    L"y,ou're it n,ow", L"c,atch me s,lowly" };
static const wchar_t *CW_CATCH[] = { L"g,ot y,ou", L"c,aught y,ou ;-;",
    L"t,ag. ha", L"t,oo s,low" };
static const wchar_t *CW_TAGEND[] = { L"i'm t,ired n,ow", L"o,kay i'm d,one",
    L"my l,egs q,uit", L"g,ood g,ame i g,uess" };
static const wchar_t *CW_KNOCK[] = { L"OW,, w,hat w,as th,at", L"\x00bfQ,U\x00c9?!", L"wh,o th,rew th,at",
    L"w,atch it", L"w,ho d,id t,hat", L"r,ude" };
static const wchar_t *CW_HUG[] = { L"...h,ug?", L"c,ome h,ere i g,uess",
    L"ok o,ne h,ug", L"c,ome h,ere" };
static const wchar_t *CW_HUGBACK[] = { L"...o,kay", L"o,kay o,kay", L"...\x2665",
    L"w,arm", L"t,hanks", L"ok t,hat h,elped" };
static const wchar_t *CW_SHOT[] = { L"AY,,", L"OW,, \x00bfqu\x00e9?!", L"y,ou sh,ot m,e??", L"th,at h,urt ;-;", L"i'm l,eaking,,",
    L"st,op sh,ooting m,e", L"\x00bfp,or qu\x00e9?!", L"n,ot c,ool", L"m,y c,lock,,", L"r,ude",
    L"n,ot t,he g,ears", L"ay q,ue d,olor", L"w,hy w,ould y,ou", L"i,'m t,icking w,eird", L"s,top it", L"t,hat's n,ot f,unny" };
static const wchar_t *CW_SCARED[] = { L"\x00a1g,un!!", L"is th,at a g,un??", L"o,kay n,ope", L"w,hy d,o y,ou h,ave th,at",
    L"p,ut th,at d,own,,", L"d,on't sh,oot,,", L"r,un r,un r,un",
    L"p,ut it a,way", L"n,ot me", L"i,'m j,ust a c,lock", L"no no no" };
static const wchar_t *CW_MOURN[] = { L"...", L"n,o,,", L"h,ey,, w,ake up,,", L"w,hy w,ould y,ou d,o th,at", L"th,is isn't f,unny",
    L"p,lease g,et up", L"t,his is b,ad", L"i,'ll w,ait w,ith y,ou", L"c,ome b,ack" };
static const wchar_t *CW_REVIVE[] = { L"...i'm al,ive?", L"wh,at h,appened", L"m,y h,ead,,", L"d,id i d,ie", L"n,ever d,o th,at ag,ain",
    L"w,hat y,ear is it", L"i,'m t,icking a,gain", L"t,hat w,as d,ark" };
static const wchar_t *CW_PATCH[] = { L"th,anks,,", L"b,etter", L"st,ill h,urts,,", L"o,kay. f,ixed.",
    L"m,uch b,etter", L"y,ou f,ixed me", L"g,racias" };

/* ============================================================ Counterclockwise */
static const wchar_t *CC_IDLE[] = { L"heyyy", L"yams!!", L"where's my brother lol", L"im so bored", L"ooo shiny screen", L"hiii :D",
    L"yams yams yams", L"lets gooo", L"whatcha doin", L"this is so yams", L"bored bored bored", L"wanna hang out?", L"im so hungry rn",
    L"snack time?", L"ur screen is cute", L"where's everyone lol", L"hehe", L"vibing", L"this desktop slaps", L"yams fr", L"omg hi",
    L"should i nap", L"ur doing great btw", L"lol", L"i could eat a whole cake", L"ok but like... yams", L"drink water!!",
    L"bro is so sleepy lol", L"i love it here",
    L"yams o'clock", L"i wanna do something", L"this wallpaper is cute", L"brooo im bored", L"who wants to dance", L"i'm speedrunning being bored", L"where did mina go", L"guess what. yams", L"i love this corner", L"ur fan is loud lol", L"i did a little spin", L"play some music pls", L"omg a new window", L"i'm so silly rn", L"are we doing anything", L"i wanna hat", L"mashed yams or baked yams", L"hiiii again", L"u look busy. anyway", L"i found a pixel", L"it's snack o'clock", L"my brother is so grumpy", L"bet i can jump higher", L"i'm the fun one", L"what if i just yell", L"yaaaams", L"ok i'm calm now", L"i lied i'm not calm", L"touch grass later tho", L"u got this", L"we should have a party", L"lowkey sleepy", L"highkey hungry", L"la la la",
    L"i'm on a yam diet. only yams", L"ur cursor is so fast", L"i named a pixel. her name is pam", L"do a backflip. no u", L"i'm soooo normal", L"wanna start a band", L"i call the top window", L"be right back. jk i live here", L"snack break part two" };
static const wchar_t *CC_CLICK[] = { L"hey!!", L"lol what", L"boop", L"yams?", L"hehe stop", L"u poked me!!", L"haha hey", L"boop boop",
    L"rude lol", L"hiii",
    L"boop back", L"what's up!!", L"that tickles", L"yes bestie", L"u rang", L"heyyy", L"ow lol",
    L"hi again lol", L"dude same" };
static const wchar_t *CC_DRAG[] = { L"wheee!!", L"put me down lol", L"WAIT WAIT", L"yams!!!", L"where r we going??", L"weeee",
    L"this is so fun lol", L"dont drop me!!",
    L"wheee higher", L"where we going bestie", L"ok but careful", L"i'm a bird now", L"my yams" };
static const wchar_t *CC_THROWN[] = { L"WHEEEE", L"yaaams!!", L"AAAA lol", L"im flyinggg",
    L"YAAAAMS", L"wooooo", L"AGAIN AGAIN", L"i believe i can fly" };
static const wchar_t *CC_LAND[] = { L"oof lol", L"im ok!!", L"again!!", L"10/10 landing", L"lmao ow", L"do it again!!",
    L"ow lol", L"10 out of 10", L"my butt", L"that was fun tho", L"oof",
    L"nailed it", L"floor hug" };
static const wchar_t *CC_GETUP[] = { L"im good!!", L"that was fun", L"again again", L"lol", L"no damage lol",
    L"i'm good!!", L"walk it off", L"that was so yams", L"again?" };
static const wchar_t *CC_WAKE[] = { L"huh?? im up im up", L"five more mins", L"huh?? oh hi", L"was napping lol",
    L"huh yams?", L"i'm up i'm up", L"was i snoring", L"hi" };
static const wchar_t *CC_PET[] = { L"hehe \x2665", L"aww ty!!", L"yams \x2665", L"more pls", L"hehe thank u", L"ur sweet", L"\x2665\x2665",
    L"hehehe yes", L"ur so nice", L"best day",
    L"yesss", L"ok ilysm" };
static const wchar_t *CC_WAVE[] = { L"hiii!!", L"heyyy", L"yoooo",
    L"hiii", L"yo yo", L"heyo" };
static const wchar_t *CC_HI[] = { L"hiii!!", L"im here!!", L"yams! hi!!",
    L"i'm here!!", L"miss me?" };
static const wchar_t *CC_BYE[] = { L"byeee \x2665", L"see ya!!", L"bye bye lol",
    L"byeee", L"later gator" };
static const wchar_t *CC_ZZZ[] = { L"zzz", L"zzz... yams...",
    L"zz yams zz", L"mmm... yams" };
static const wchar_t *CC_WINDOW[] = { L"ooo high up", L"im on ur window lol", L"nice spot",
    L"i'm so tall", L"top of the world", L"cute window", L"don't close it pls" };
static const wchar_t *CC_RIDE[] = { L"WHEE", L"this is a ride!!", L"faster lol",
    L"wheeee", L"faster!!", L"my tummy" };
static const wchar_t *CC_STARE[] = { L"hi?? lol", L"whatcha lookin at", L"ur cursor is cute",
    L"hiii?", L"u ok there", L"take a pic lol" };
static const wchar_t *CC_HOP[] = { L"boing!!", L"hop hop", L"yams!",
    L"yeet", L"watch this" };
static const wchar_t *CC_MORNING[] = { L"good morning!!", L"mornin sunshine",
    L"goooood morning", L"breakfast yams?", L"rise and shine" };
static const wchar_t *CC_NIGHT[] = { L"go to bed lol", L"it's late silly",
    L"sleepover time", L"it's late lol", L"nighty night soon" };
static const wchar_t *CC_COMFORT[] = { L"u ok??", L"omg are u alive lol", L"that looked like it hurt",
    L"u ok bestie??", L"aww that hurt huh", L"i got u" };
static const wchar_t *CC_TAG[] = { L"tag!! ur it lol", L"tag tag!!",
    L"ur it!!", L"bet u can't get me" };
static const wchar_t *CC_CATCH[] = { L"gotcha lol", L"got u!!",
    L"gotcha!!", L"yoink" };
static const wchar_t *CC_TAGEND[] = { L"ok im done lol", L"im out of breath",
    L"ok timeout", L"that was so fun" };
static const wchar_t *CC_KNOCK[] = { L"hey!! lol", L"OOF", L"bowling?? lol",
    L"hey watch it lol", L"oopsie", L"ow ow" };
static const wchar_t *CC_HUG[] = { L"hug!!", L"come here!!", L"group hug!!",
    L"c'mere" };
static const wchar_t *CC_HUGBACK[] = { L"hehe \x2665", L"yams \x2665", L"aww",
    L"awww", L"best hug", L"squeeze" };
static const wchar_t *CC_SHOT[] = { L"OW!! hey!!", L"bro u shot me??", L"ow ow ow", L"not yams!!", L"that's NOT funny",
    L"im leaking lol", L"OUCH", L"why meee",
    L"ow!! hey", L"not cool", L"my yams", L"stop it pls", L"owie", L"why me" };
static const wchar_t *CC_SCARED[] = { L"is that a GUN", L"bro put that down", L"nope nope nope", L"RUN", L"ummm??", L"not yams!!",
    L"nuh uh", L"put that down", L"i'm too cute for this", L"nope nope" };
static const wchar_t *CC_MOURN[] = { L"no no no", L"hey get up!!", L"this isn't funny", L"...", L"wake up!!",
    L"no no get up", L"this isn't fun", L"please wake up", L"i'll save u a yam" };
static const wchar_t *CC_REVIVE[] = { L"im back!! lol", L"what happened", L"did i die lol", L"yams?", L"never again",
    L"i'm back baby", L"whoa trippy", L"did i miss snacks" };
static const wchar_t *CC_PATCH[] = { L"thx!!", L"good as new", L"yams \x2665", L"all better",
    L"thanks bestie", L"all better!", L"u rock" };

/* ============================================================ Mina */
static const wchar_t *MI_IDLE[] = { L"...", L"hello.", L"it's quiet here.", L"have you eaten?", L"where did he wander off to...",
    L"take a break, okay?", L"hm.", L"a peaceful day.", L"i should tidy up.", L"where is everyone.", L"you work hard.",
    L"remember to drink water.", L"hm. quiet.", L"my sleeves are getting dusty.", L"is he napping again.", L"i'll wait here.",
    L"don't stay up too late.", L"patience.", L"what a strange place.", L"stretch your back.",
    L"the light is nice today.", L"i could make tea.", L"you've been sitting a long time.", L"it's a little cold.", L"i wonder how he is.", L"the children are loud today.", L"fold your shoulders back.", L"i don't mind waiting.", L"one thing at a time.", L"that's a lot of windows.", L"you should eat something warm.", L"i'm thinking of soup.", L"be gentle with yourself.", L"it will be fine.", L"someone should dust here.", L"i like this spot.", L"your eyes look tired.", L"breathe slowly.", L"there's no hurry.", L"he forgot his coat again.",
    L"the afternoon is slow.", L"i could mend something.", L"he'd forget his head.", L"sit up properly.", L"a warm bath would be nice.", L"the little one needs a nap.", L"i hear rain. or a fan.", L"i'll keep watch.", L"it's alright to rest.", L"eat before you work.", L"so many icons.", L"i tidied a little." };
static const wchar_t *MI_CLICK[] = { L"yes?", L"hm?", L"please don't.", L"...what is it?", L"i'm here.", L"do you need something?",
    L"...yes, hello.", L"that tickles. a little.",
    L"gently, please.", L"you called?", L"yes, dear?", L"i felt that.", L"what's wrong?", L"patience.",
    L"i'm listening.", L"hm, dear?" };
static const wchar_t *MI_DRAG[] = { L"put me down, please.", L"...really?", L"this is undignified.", L"careful with my sleeves.",
    L"where are we going.", L"i would prefer to walk.",
    L"careful, now.", L"set me down.", L"my sleeves!", L"where are we going?" };
static const wchar_t *MI_THROWN[] = { L"...!", L"oh dear.", L"not again.",
    L"oh!", L"my goodness!" };
static const wchar_t *MI_LAND[] = { L"...ow.", L"careful.", L"...my hair.", L"that was unnecessary.", L"i'm alright.",
    L"that was careless.", L"hm. rough.",
    L"oh, my back." };
static const wchar_t *MI_GETUP[] = { L"...composure.", L"i'm fine. thank you.", L"let's not do that again.", L"hm.",
    L"i'm fine, truly.", L"let me fix my sleeves.", L"no harm done.", L"don't worry." };
static const wchar_t *MI_WAKE[] = { L"...hm? i'm awake.", L"you woke me.", L"...i was resting my eyes.",
    L"oh. i dozed off.", L"hm? yes?", L"what time is it?" };
static const wchar_t *MI_PET[] = { L"...thank you.", L"\x2665", L"that's nice.", L"...hm.", L"that's kind of you.",
    L"thank you.", L"that's kind.", L"...that's nice.", L"you're sweet.",
    L"that's soothing.", L"mm. thank you." };
static const wchar_t *MI_WAVE[] = { L"hello.", L"hi.", L"good to see you.",
    L"good day.", L"hello there." };
static const wchar_t *MI_HI[] = { L"hello.", L"i'm here.",
    L"i've arrived.", L"you wanted me?" };
static const wchar_t *MI_BYE[] = { L"goodbye.", L"take care.",
    L"rest well.", L"goodbye for now." };
static const wchar_t *MI_ZZZ[] = { L"...", L"zz.",
    L"...hm...", L"zz..." };
static const wchar_t *MI_WINDOW[] = { L"a nice view.", L"it's quite high.",
    L"a fine view.", L"i can watch everyone.", L"don't move it, please." };
static const wchar_t *MI_RIDE[] = { L"...we're moving.", L"please steady the window.",
    L"slowly, please.", L"oh, steady." };
static const wchar_t *MI_STARE[] = { L"can i help you?", L"...you're staring.", L"hello there.",
    L"is something on my face?", L"you're thinking hard." };
static const wchar_t *MI_HOP[] = { L"...hop.", L"is that enough?",
    L"there we are.", L"light steps." };
static const wchar_t *MI_MORNING[] = { L"good morning.", L"did you sleep well?" };
static const wchar_t *MI_NIGHT[] = { L"it's late. rest.", L"go to sleep soon.",
    L"it's late, dear.", L"go to bed soon." };
static const wchar_t *MI_COMFORT[] = { L"are you hurt?", L"let me see.", L"...are you alright?",
    L"here, sit a moment.", L"it's alright now." };
static const wchar_t *MI_TAG[] = { L"tag.", L"you're it.",
    L"your turn.", L"come along." };
static const wchar_t *MI_CATCH[] = { L"caught you.", L"got you.",
    L"there you are.", L"caught." };
static const wchar_t *MI_TAGEND[] = { L"that's enough.", L"i need to sit down.",
    L"enough running.", L"that was pleasant." };
static const wchar_t *MI_KNOCK[] = { L"...!", L"who threw that.", L"how rude.",
    L"please be careful.", L"oh my." };
static const wchar_t *MI_HUG[] = { L"come here.", L"a hug?",
    L"you look like you need this." };
static const wchar_t *MI_HUGBACK[] = { L"...\x2665", L"there, there.", L"hm. alright.",
    L"...thank you.", L"i needed that." };
static const wchar_t *MI_SHOT[] = { L"...!", L"how rude.", L"that hurt.", L"stop that.", L"...was that necessary?",
    L"my sleeves...", L"ngh.",
    L"that hurts.", L"stop, please.", L"how cruel.", L"...ow." };
static const wchar_t *MI_SCARED[] = { L"put that away.", L"...is that a gun.", L"everyone, behind me.", L"don't you dare.", L"stay calm.",
    L"not near the children.", L"please don't." };
static const wchar_t *MI_MOURN[] = { L"...", L"no...", L"please get up.", L"...why.", L"how could you.",
    L"...wake up.", L"i'm right here.", L"not like this." };
static const wchar_t *MI_REVIVE[] = { L"...i'm alright.", L"what happened?", L"hm. i'm back.", L"let's not do that again.",
    L"...oh. hello.", L"i'm back.", L"thank you." };
static const wchar_t *MI_PATCH[] = { L"thank you.", L"much better.", L"hm. that will do.",
    L"you're very gentle." };

/* ============================================================ Yottsu */
static const wchar_t *YO_IDLE[] = { L"hi hi hi!!", L"what are we doing today??", L"this is fun!!", L"dad!! look!!", L"mom!!", L"hehe",
    L"i'm bored!! play with me", L"wanna see a trick?", L"today is the best day!!", L"can we play tag??", L"i love it here!!",
    L"look at my horns!!", L"my tail is so cool", L"is it snack time?", L"hehehe", L"i'm so happy!!", L"where's dad??", L"where's mom??",
    L"aunt mia!!", L"let's go on an adventure!!", L"you're my favorite!!", L"wanna race??", L"i can jump really high!!", L"boop!",
    L"guess what guess what!!", L"i found a shiny!!", L"can i have a sticker??", L"i'm a dragon today!!", L"watch me spin!!", L"are we there yet??", L"i wanna go up high!!", L"let's build a fort!!", L"i drew you a picture!!", L"i ate a whole cookie!!", L"my tail wagged!!", L"who wants to race??", L"i'm not tired!!", L"story time??", L"i made a new friend!!", L"can i keep the cursor??", L"this window is my castle!!", L"i'm so brave!!", L"la la laaa!!", L"do you like my horns??", L"i can count to twenty!!", L"one two three jump!!", L"hi again!!", L"play play play!!",
    L"i lost my sock!!", L"can we get a puppy??", L"i'm the boss today!!", L"look i can spin twice!!", L"i'm a secret agent!!", L"the floor is lava!!", L"i made up a song!!", L"wanna be my sidekick??", L"i'm growing!! look!!", L"nobody move i'm counting!!", L"can i have a window of my own??", L"i love yams too!!", L"rawr!!", L"i'm sleepy. no i'm not!!" };
static const wchar_t *YO_CLICK[] = { L"hehe that tickles", L"hey!!", L"boop!", L"again!!", L"hehe again!!", L"you found me!!", L"tickle attack!!",
    L"hihi!!", L"poke poke back!!", L"that's my nose!!", L"yes??", L"hee hee",
    L"you got me!!", L"hehe stooop" };
static const wchar_t *YO_DRAG[] = { L"WHEEE", L"higher!!", L"we're flying!!", L"this is the best!!", L"spin me!!", L"WOOO",
    L"wheee up!!", L"higher higher!!", L"i'm flying!!", L"don't drop me!!" };
static const wchar_t *YO_THROWN[] = { L"WHEEEEE!!", L"i'm flying!!", L"YAHOO", L"woooo!!",
    L"WEEEEE!!", L"AGAIN!!", L"i'm a comet!!",
    L"LOOK AT MEEE" };
static const wchar_t *YO_LAND[] = { L"again!! again!!", L"ow hehe", L"i'm okay!!", L"that was awesome!!", L"do it again!!",
    L"oopsie!!", L"i didn't cry!!", L"owie...", L"i'm ok!!",
    L"boop. i'm down" };
static const wchar_t *YO_GETUP[] = { L"again!! again!!", L"i'm okay!!", L"that was so fun!!", L"hehe",
    L"all better!!", L"i'm tough!!" };
static const wchar_t *YO_WAKE[] = { L"i'm up!! i'm up!!", L"huh? morning!!", L"i'm awake!! what did i miss??",
    L"is it morning??", L"i wasn't napping!!", L"can we play now??" };
static const wchar_t *YO_PET[] = { L"hehe \x2665", L"more!!", L"\x2665\x2665\x2665", L"hehehe", L"i love you too!!", L"more pets!!",
    L"hehehe more!!", L"i love pats!!", L"you're the best!!", L"purr!!",
    L"yayyy pats!!", L"don't stop!!" };
static const wchar_t *YO_WAVE[] = { L"hiii!!", L"hello hello!!", L"heyyy!!",
    L"hiiii!!", L"look i'm waving!!" };
static const wchar_t *YO_HI[] = { L"hiii!!", L"i'm here!!", L"hello!!",
    L"it's me!!", L"i'm here yay!!" };
static const wchar_t *YO_BYE[] = { L"bye bye!!", L"see you later!!" };
static const wchar_t *YO_ZZZ[] = { L"zzz...", L"zzz... snacks...",
    L"zzz cookies...", L"zz dad..." };
static const wchar_t *YO_WINDOW[] = { L"i'm so tall now!!", L"look how high i am!!",
    L"my castle!!", L"look look!!" };
static const wchar_t *YO_RIDE[] = { L"WHEEE!!", L"faster faster!!",
    L"wheee it moves!!" };
static const wchar_t *YO_STARE[] = { L"hi!! hi!!", L"are you playing with me??", L"peekaboo!!",
    L"are we playing??" };
static const wchar_t *YO_HOP[] = { L"boing boing!!", L"higher!!", L"jump jump!!",
    L"watch me!!" };
static const wchar_t *YO_MORNING[] = { L"good morning!!", L"it's morning!! yay!!",
    L"wake up wake up!!" };
static const wchar_t *YO_NIGHT[] = { L"i'm not sleepy!!", L"is it bedtime?",
    L"five more minutes??", L"i'm not sleepy..." };
static const wchar_t *YO_COMFORT[] = { L"are you okay??", L"i'll kiss it better!!",
    L"does it hurt??", L"don't cry!!" };
static const wchar_t *YO_TAG[] = { L"tag!! you're it!!", L"tag!! hehe",
    L"you're it!!", L"can't catch me!!" };
static const wchar_t *YO_CATCH[] = { L"got you!!", L"caught you!! hehe",
    L"got youuu!!", L"i win!!" };
static const wchar_t *YO_TAGEND[] = { L"i'm tired!! that was fun!!", L"again later!!",
    L"again tomorrow!!", L"my legs are noodles!!" };
static const wchar_t *YO_KNOCK[] = { L"STRIKE!!", L"whoa!!", L"hehe ow!!",
    L"whoa hehe", L"bonk!!" };
static const wchar_t *YO_HUG[] = { L"hug!!", L"HUG!!", L"group hug!!",
    L"biiig hug!!", L"hug attack!!" };
static const wchar_t *YO_HUGBACK[] = { L"hehe \x2665", L"i love hugs!!",
    L"yaaay!!", L"squeezy!!" };
static const wchar_t *YO_SHOT[] = { L"OW!!", L"that hurts!!", L"why?? ;-;", L"MOOOM!!", L"DAD!!", L"owie owie",
    L"that's not a game!!", L"hey!! ;-;",
    L"owie!! no!!", L"that hurts!! ;-;", L"stop it!!", L"dad!! help!!" };
static const wchar_t *YO_SCARED[] = { L"is that a gun??", L"i'm scared!!", L"mom!!", L"dad!!", L"hide!!", L"don't shoot!!",
    L"i don't like it!!", L"put it down please!!" };
static const wchar_t *YO_MOURN[] = { L"wake up!! ;-;", L"no no no!!", L"...?", L"are you sleeping??", L"get up!!",
    L"wake up wake up!!", L"this is a bad game...", L"please? ;-;" };
static const wchar_t *YO_REVIVE[] = { L"i'm okay!!", L"what happened??", L"i had a weird dream", L"hehe i'm back!!",
    L"yay i'm back!!", L"i had a weird dream!!" };
static const wchar_t *YO_PATCH[] = { L"all better!!", L"thank you!!", L"bandaid!!",
    L"bandaid!! cool!!" };

/* generated by art/newlines.py: Brandon, Gabrielle, Cici, Elia, No Name */
static const wchar_t *BR_IDLE[] = { L"...hey.", L"i need a white monster", L"tired.", L"hm.", L"don't look at me like that", L"is it break time yet", L"coffee...", L"i have a shift later", L"...yottsu?", L"nice screen i guess", L"i'm fine.", L"sleepy", L"my hair is in my eyes again",
    L"...need sleep.", L"who drank my monster.", L"my feet hurt.", L"i could nap right here.", L"work was long.", L"is it friday.", L"hm. whatever.", L"don't make me walk.", L"i'm not grumpy.", L"...ok a little grumpy.", L"where's my hoodie.", L"five more hours.", L"too bright.", L"...did you eat.", L"one more monster won't hurt.", L"i should text back.", L"nah.", L"quiet is good.",
    L"...one more hour.", L"my charger's dead.", L"i'm good. probably." };
static const wchar_t *BR_CLICK[] = { L"...what.", L"hey.", L"stop.", L"ow.", L"i'm awake, i'm awake", L"yeah?",
    L"yes?", L"poke me again. see.", L"i'm busy doing nothing.", L"huh.", L"not now.",
    L"mm?" };
static const wchar_t *BR_DRAG[] = { L"put me down.", L"whoa-", L"...seriously?", L"i'm gonna be sick",
    L"down. please.", L"i'm too tired for this.", L"ok, where.", L"my monster!" };
static const wchar_t *BR_THROWN[] = { L"AAA-", L"why", L"not cool!!", L"ugh-",
    L"nope nope", L"WHY", L"oh come on" };
static const wchar_t *BR_LAND[] = { L"ow.", L"my back...", L"ugh.", L"...cool.",
    L"that's gonna bruise.", L"...ow man.", L"great.", L"i'm staying down." };
static const wchar_t *BR_GETUP[] = { L"i'm fine.", L"ugh.", L"...whatever.", L"that hurt.",
    L"i'm up. unfortunately.", L"...fine.", L"that woke me up." };
static const wchar_t *BR_WAKE[] = { L"huh... i was asleep", L"five more minutes", L"...what time is it",
    L"...what time is it.", L"am i late.", L"huh." };
static const wchar_t *BR_PET[] = { L"...thanks.", L"oh.", L"\x2665", L"that's... nice",
    L"...not bad.", L"don't tell anyone.", L"ok. keep going.", L"hm. thanks." };
static const wchar_t *BR_WAVE[] = { L"hey.", L"...hi.",
    L"sup.", L"...yo." };
static const wchar_t *BR_HI[] = { L"...hey.",
    L"...i'm here.", L"hey, what'd i miss." };
static const wchar_t *BR_BYE[] = { L"see ya.", L"bye.",
    L"clocking out.", L"later." };
static const wchar_t *BR_ZZZ[] = { L"zzz...", L"...",
    L"...monster...", L"zz... no overtime" };
static const wchar_t *BR_WINDOW[] = { L"high up here.", L"don't drop me.",
    L"decent spot.", L"good place to hide.", L"don't drag it." };
static const wchar_t *BR_RIDE[] = { L"whoa whoa", L"slow down...",
    L"cut it out.", L"i'm gonna hurl." };
static const wchar_t *BR_STARE[] = { L"...what?", L"you're staring.",
    L"what's up." };
static const wchar_t *BR_HOP[] = { L"hup.", L"...okay.",
    L"...didn't need to do that." };
static const wchar_t *BR_MORNING[] = { L"too early.", L"morning... coffee first",
    L"coffee first." };
static const wchar_t *BR_NIGHT[] = { L"should be asleep.", L"night shift vibes",
    L"go to sleep.", L"night shift vibes." };
static const wchar_t *BR_COMFORT[] = { L"you okay?", L"hey... you alright?",
    L"you good?", L"that looked rough.", L"here. sit." };
static const wchar_t *BR_TAG[] = { L"...fine. tag.", L"you're it.",
    L"you're it. i guess.", L"go on." };
static const wchar_t *BR_CATCH[] = { L"got you.", L"tag.",
    L"easy." };
static const wchar_t *BR_TAGEND[] = { L"i'm out of breath.", L"okay i give up",
    L"i'm done running.", L"ok break." };
static const wchar_t *BR_KNOCK[] = { L"ow!!", L"hey!",
    L"hey.", L"watch it." };
static const wchar_t *BR_HUG[] = { L"...c'mere.", L"hug?",
    L"...fine. hug.", L"c'mere." };
static const wchar_t *BR_HUGBACK[] = { L"...\x2665", L"oh. okay.",
    L"...thanks.", L"needed that." };
static const wchar_t *BR_SHOT[] = { L"ow!!", L"what the-", L"that HURT", L"why...",
    L"ow. seriously?", L"stop.", L"not funny.", L"that's a problem." };
static const wchar_t *BR_SCARED[] = { L"is that a gun??", L"nope.", L"put it down...", L"i just wanna go home",
    L"put it down.", L"whoa, chill." };
static const wchar_t *BR_MOURN[] = { L"...no.", L"hey. get up.", L"come on...",
    L"...no way.", L"don't do this." };
static const wchar_t *BR_REVIVE[] = { L"...what happened", L"i'm... okay?", L"ow.",
    L"...did i die.", L"i want a refund." };
static const wchar_t *BR_PATCH[] = { L"thanks.", L"better." };
static const wchar_t *GA_IDLE[] = { L"hmph.", L"what are you looking at?", L"don't touch my ears.", L"ugh, boring.", L"i want snacks.", L"my hair is perfect today.", L"fine.", L"...whatever.", L"is anyone even here?", L"this screen is okay i guess", L"hmm.",
    L"i'm so over this.", L"someone entertain me.", L"my tail needs brushing.", L"this place lacks style.", L"hmph, amateurs.", L"i deserve a snack.", L"don't stare at my ribbon.", L"i could run this desktop better.", L"who picked this wallpaper.", L"not that i care.", L"my nails are fine, thanks.", L"is that dust?", L"i'm obviously the cutest.", L"ugh, waiting." };
static const wchar_t *GA_CLICK[] = { L"hey!", L"don't poke me.", L"rude!", L"what?", L"hmph!",
    L"excuse me?", L"hands to yourself.", L"what now?", L"ugh, you.", L"manners!" };
static const wchar_t *GA_DRAG[] = { L"put me DOWN.", L"my ears!!", L"excuse me?!", L"ugh!!",
    L"unhand me!", L"careful with the hair!", L"this is kidnapping!", L"i'll bite!" };
static const wchar_t *GA_THROWN[] = { L"HEY!!", L"how DARE you", L"AAAA", L"my hair!!",
    L"NOT MY RIBBON", L"you're so dead!", L"eek!" };
static const wchar_t *GA_LAND[] = { L"ow!", L"ugh.", L"my skirt...", L"rude.",
    L"my knees!", L"that was on purpose. no.", L"ow ow ow.", L"unbelievable." };
static const wchar_t *GA_GETUP[] = { L"hmph.", L"i'm fine. obviously.", L"never again.", L"...ow.",
    L"i meant to do that.", L"don't you dare laugh." };
static const wchar_t *GA_WAKE[] = { L"wha- i was napping!", L"hmph. awake.", L"five more minutes...",
    L"i was resting my eyes.", L"who woke me?!", L"what!" };
static const wchar_t *GA_PET[] = { L"...okay, maybe that's nice.", L"\x2665", L"hmph... fine.", L"don't stop.",
    L"...acceptable.", L"don't stop. i mean whatever.", L"hmph. nice.", L"purr... no." };
static const wchar_t *GA_WAVE[] = { L"hi.", L"hey.",
    L"hi, i guess.", L"oh, it's you." };
static const wchar_t *GA_HI[] = { L"hmph. hi.",
    L"you may greet me.", L"i've arrived." };
static const wchar_t *GA_BYE[] = { L"bye.", L"later.",
    L"finally.", L"don't miss me." };
static const wchar_t *GA_ZZZ[] = { L"zzz", L"...mm",
    L"hmph... zz", L"mm... snacks" };
static const wchar_t *GA_WINDOW[] = { L"nice view.", L"i like it up here.",
    L"i look great up here.", L"my window now.", L"don't minimize me!" };
static const wchar_t *GA_RIDE[] = { L"whoa!", L"careful!!",
    L"stop it this instant!", L"my hair!" };
static const wchar_t *GA_STARE[] = { L"...what?", L"stop staring.",
    L"like what you see?", L"quit gawking." };
static const wchar_t *GA_HOP[] = { L"hop!", L"boing.",
    L"graceful, right?", L"watch and learn." };
static const wchar_t *GA_MORNING[] = { L"morning. ugh.", L"too early...",
    L"don't talk to me yet.", L"morning, i suppose." };
static const wchar_t *GA_NIGHT[] = { L"sleepy...", L"it's late.",
    L"beauty sleep time.", L"it's late, idiot." };
static const wchar_t *GA_COMFORT[] = { L"are you okay?", L"hey... you hurt?",
    L"are you hurt? not that i care.", L"get up, dummy.", L"here, let me see." };
static const wchar_t *GA_TAG[] = { L"tag! you're it!", L"catch me if you can.",
    L"you're it, slowpoke.", L"as if you'd catch me." };
static const wchar_t *GA_CATCH[] = { L"got you!", L"tag!",
    L"ha! got you.", L"too easy." };
static const wchar_t *GA_TAGEND[] = { L"i win. obviously.", L"okay okay i'm tired",
    L"i won. obviously.", L"no more running." };
static const wchar_t *GA_KNOCK[] = { L"HEY!", L"watch it!",
    L"watch where you're going!", L"hey!!" };
static const wchar_t *GA_HUG[] = { L"...fine. hug.", L"c'mere.",
    L"only once.", L"come here, dummy." };
static const wchar_t *GA_HUGBACK[] = { L"...\x2665", L"hmph. okay.",
    L"...hmph. thanks.", L"don't get used to it." };
static const wchar_t *GA_SHOT[] = { L"OW!!", L"are you serious?!", L"that hurt!!", L"my dress!!",
    L"how DARE you!", L"ow!! stop!", L"my outfit!", L"that hurts, jerk!" };
static const wchar_t *GA_SCARED[] = { L"is that a GUN?!", L"no no no", L"put that away!!", L"eek!",
    L"put that down!", L"don't point it here!" };
static const wchar_t *GA_MOURN[] = { L"no...", L"get up!!", L"this isn't funny!",
    L"get up, you idiot...", L"this isn't funny.", L"please." };
static const wchar_t *GA_REVIVE[] = { L"...what happened?", L"ugh, my head", L"hmph. i'm fine.",
    L"ugh, my hair.", L"i'm back. rejoice." };
static const wchar_t *GA_PATCH[] = { L"thanks.", L"better. i guess.",
    L"not bad.", L"...thank you." };
static const wchar_t *CI_IDLE[] = { L":3", L"hiii :3", L"hehe", L"box head gang", L"i'm a fox in a box!", L"yay!!", L"boop", L"what are we doing? :3", L"i love it here!!", L"snack time?", L":D", L"wiggle wiggle", L"everyone say hi!!",
    L"wag wag :3", L"who wants to play", L"i made a box fort", L"beep boop fox", L"my ears go flop", L"i'm comfy :D", L"let's hang out!!", L"found a crumb", L"zoomies soon", L"today is sparkly", L"i like you guys :3", L"sniff sniff", L"wanna see my tail", L"is it treat time", L"la de da", L"i'm a good fox", L"corner nap? :3", L"what's that window" };
static const wchar_t *CI_CLICK[] = { L"boop! :3", L"hehe hi!", L"eep!", L"hey!! :3", L"what what?",
    L"hi hi :3", L"pokey!", L"yip!", L"that's my box!", L"hehe stoppp" };
static const wchar_t *CI_DRAG[] = { L"wheee!!", L"up up up!", L"my tail!!", L"flying fox!",
    L"i'm airborne :D", L"careful with the box", L"where to??", L"whoaaa" };
static const wchar_t *CI_THROWN[] = { L"WHEEEE", L"aaaa :3", L"flying!!", L"yippee!!",
    L"yipe!!", L"fox rocket!!", L"AAA :3" };
static const wchar_t *CI_LAND[] = { L"oof!", L"hehe ow", L"i'm okay!!", L"boing!",
    L"ouchie :3", L"my box!", L"soft landing... not", L"oof oof" };
static const wchar_t *CI_GETUP[] = { L"again!! :3", L"i'm okay!", L"hehe", L"that was fun!",
    L"all good :3", L"shake it off", L"again again" };
static const wchar_t *CI_WAKE[] = { L"huh? :3", L"i'm up i'm up!", L"mmm... hi",
    L"i was dreaming of snacks", L"hiii" };
static const wchar_t *CI_PET[] = { L"\x2665", L"hehe :3", L"more pls!!", L"\x2665\x2665", L"purr... wait",
    L"purr :3", L"right there", L"i love scritches", L"hehehe" };
static const wchar_t *CI_WAVE[] = { L"hiii!!", L"hello hello!",
    L"haiii", L":3 hi" };
static const wchar_t *CI_HI[] = { L"hiii :3",
    L"it's cici!!", L"i'm heree" };
static const wchar_t *CI_BYE[] = { L"byeee \x2665", L"see you!!",
    L"bai bai :3", L"see u soon" };
static const wchar_t *CI_ZZZ[] = { L"zzz :3", L"mmm...",
    L"yip... zz", L"zz :3" };
static const wchar_t *CI_WINDOW[] = { L"so high!!", L"look at me!!",
    L"so high :3", L"my new den", L"pretty view" };
static const wchar_t *CI_RIDE[] = { L"wheee!", L"faster!!",
    L"wheee wobbly", L"hold still pls" };
static const wchar_t *CI_STARE[] = { L"hi? :3", L"hehe you're looking at me",
    L":3?", L"u looking at me" };
static const wchar_t *CI_HOP[] = { L"boing!", L"hop hop :3",
    L"pounce!", L"hop hop" };
static const wchar_t *CI_MORNING[] = { L"good morning!! :3", L"morning!!",
    L"morningg :3", L"sun is up!!" };
static const wchar_t *CI_NIGHT[] = { L"sleepy fox...", L"night night :3",
    L"sleepy fox", L"curl up time" };
static const wchar_t *CI_COMFORT[] = { L"are you okay?? ;-;", L"aww come here",
    L"u ok?? :c", L"i'll sit with u", L"boop to heal" };
static const wchar_t *CI_TAG[] = { L"tag!! you're it :3", L"can't catch me!",
    L"tag :3", L"chase me!!" };
static const wchar_t *CI_CATCH[] = { L"gotcha!!", L"tag! :3",
    L"pounced u", L"gotcha :D" };
static const wchar_t *CI_TAGEND[] = { L"hehe that was fun!", L"okay i'm tired :3",
    L"fox is tired", L"that was fun :3" };
static const wchar_t *CI_KNOCK[] = { L"eep!!", L"bonk!",
    L"eep!", L"bonk" };
static const wchar_t *CI_HUG[] = { L"hug!!", L"huggies :3",
    L"fox hug!!", L"squish" };
static const wchar_t *CI_HUGBACK[] = { L"\x2665", L"hehe \x2665",
    L"cozy :3", L"yay" };
static const wchar_t *CI_SHOT[] = { L"OW!! ;-;", L"eep!!", L"why?? ;-;", L"that hurts!!",
    L"ow!! :c", L"that's mean", L"my fur!", L"stoppp" };
static const wchar_t *CI_SCARED[] = { L"eep!!", L"scary!!", L"hide!!", L"no shooting!! ;-;",
    L"scary!! put it away", L"nuh uh :c" };
static const wchar_t *CI_MOURN[] = { L"no no no ;-;", L"wake up!!", L"...?",
    L"wake up pls :c", L"don't go", L"i'll stay" };
static const wchar_t *CI_REVIVE[] = { L"i'm back!! :3", L"huh? hi!!", L"what happened? :3",
    L"i'm back :3", L"whoa" };
static const wchar_t *CI_PATCH[] = { L"thank you!! :3", L"all better!",
    L"thankiu :3", L"all fixed" };
static const wchar_t *EL_IDLE[] = { L"hehe...", L"i'm watching~", L"don't mind me~", L"such a lovely screen~", L"tea time? \x2665", L"how quiet~", L"hm hm hm~", L"so many little windows~", L"what a nice day for it~", L"smile~",
    L"my, my~", L"how amusing~", L"i wonder what you're typing~", L"don't stop on my account~", L"the little ones are lively~", L"i do love secrets~", L"fufu~", L"you seem tired, dear~", L"shall i sing~?", L"such a busy screen~", L"i see everything~", L"be a good one~", L"a lovely afternoon~", L"i'm not up to anything~" };
static const wchar_t *EL_CLICK[] = { L"ara~?", L"careful~", L"hehe, yes?", L"do you need something~?",
    L"yes, dear~?", L"my, how forward~", L"poke poke yourself~", L"hmm~?" };
static const wchar_t *EL_DRAG[] = { L"oh my~", L"how bold~", L"put me down, darling~",
    L"carrying me off~?", L"gently, sweetie~", L"how exciting~" };
static const wchar_t *EL_THROWN[] = { L"how rude~!", L"hehe~!", L"oh dear~",
    L"goodness~!", L"oh, you'll pay~", L"wheee~" };
static const wchar_t *EL_LAND[] = { L"my dress~", L"ow~", L"clumsy~",
    L"that smarts~", L"my poor knees~", L"not very nice~" };
static const wchar_t *EL_GETUP[] = { L"how embarrassing~", L"hehe~", L"i'm fine, darling~",
    L"i'm quite alright~", L"how undignified~", L"fufu, again~?" };
static const wchar_t *EL_WAKE[] = { L"mm~? awake now~", L"you woke me~",
    L"hm~? morning already", L"did i drift off~", L"yes, dear~?" };
static const wchar_t *EL_PET[] = { L"hehe~", L"\x2665", L"how sweet~",
    L"oh, you spoil me~", L"lovely~ \x2665", L"don't stop~" };
static const wchar_t *EL_WAVE[] = { L"hello~", L"hi hi~",
    L"yoo-hoo~", L"hello, dears~" };
static const wchar_t *EL_HI[] = { L"hello, darling~",
    L"did you miss me~?", L"i'm back~" };
static const wchar_t *EL_BYE[] = { L"bye bye~", L"see you soon~",
    L"ta-ta~", L"until next time~" };
static const wchar_t *EL_ZZZ[] = { L"zzz~", L"...",
    L"fufu... zz", L"mm~" };
static const wchar_t *EL_WINDOW[] = { L"a lovely view~", L"up here~",
    L"what a perch~", L"i can spy from here~" };
static const wchar_t *EL_RIDE[] = { L"wheee~", L"oh my~",
    L"oh my, so rough~", L"steady, dear~" };
static const wchar_t *EL_STARE[] = { L"see something you like~?", L"hehe~?",
    L"see something nice~?", L"my eyes are up here~" };
static const wchar_t *EL_HOP[] = { L"hop~", L"hehe~",
    L"up we go~", L"hup~" };
static const wchar_t *EL_MORNING[] = { L"good morning~", L"early bird~",
    L"good morning, sweetie~" };
static const wchar_t *EL_NIGHT[] = { L"the best hours~", L"such a lovely night~",
    L"bedtime, dear~", L"sweet dreams soon~" };
static const wchar_t *EL_COMFORT[] = { L"are you hurt~?", L"poor thing~",
    L"there, there~", L"did it hurt, sweetie~?" };
static const wchar_t *EL_TAG[] = { L"catch me~", L"you're it~",
    L"catch me if you can~", L"you're it, dear~" };
static const wchar_t *EL_CATCH[] = { L"caught you~", L"tag~",
    L"found you~", L"got you~ \x2665" };
static const wchar_t *EL_TAGEND[] = { L"how fun~", L"enough for now~",
    L"enough games~" };
static const wchar_t *EL_KNOCK[] = { L"oof~!", L"how rude~",
    L"careful, now~", L"my my~" };
static const wchar_t *EL_HUG[] = { L"come here~", L"a hug~?",
    L"come to me~", L"a squeeze~" };
static const wchar_t *EL_HUGBACK[] = { L"\x2665", L"hehe~",
    L"so warm~", L"fufu, thank you~" };
static const wchar_t *EL_SHOT[] = { L"ow~!", L"how rude~", L"that stings~", L"my dress~!",
    L"how very rude~", L"that hurts, you know~", L"you'll regret that~", L"ow~" };
static const wchar_t *EL_SCARED[] = { L"oh my~", L"how violent~", L"put that away, darling~",
    L"let's put that away~", L"now, now~" };
static const wchar_t *EL_MOURN[] = { L"...oh.", L"not like this~", L"get up, sweetie~",
    L"wake up, dear...", L"this isn't amusing.", L"please~" };
static const wchar_t *EL_REVIVE[] = { L"hehe~ i'm back~", L"what happened~?",
    L"i'm back, sweeties~", L"what a nap~" };
static const wchar_t *EL_PATCH[] = { L"thank you~", L"how kind~",
    L"aren't you kind~", L"much better~" };
static const wchar_t *NN_IDLE[] = { L"huh?", L"where am i", L"the floor is so nice", L"what's going on", L"i forgot", L"hehe... dirt", L"hm?", L"clockwise...", L"is it tuesday", L"pretty lights", L"i like this rock", L"...wait what",
    L"what was i doing", L"is this a screen", L"i like the corner", L"the sky is a rectangle", L"i have pockets? no", L"um", L"i counted a bug", L"do i live here", L"that window is big", L"i'm a guy", L"floor. nice.", L"who's that", L"i think it's later", L"hum hum", L"where's my name",
    L"is this mine", L"i found a corner", L"wait who are you", L"the clock talks" };
static const wchar_t *NN_CLICK[] = { L"huh?", L"wh-what?", L"hi?", L"oh. hello", L"?",
    L"oh", L"me?", L"that's me i think", L"hm",
    L"hey...?" };
static const wchar_t *NN_DRAG[] = { L"wheee", L"where are we going", L"oh i'm floating", L"huh",
    L"up we go i guess", L"is this normal", L"bye floor", L"neat" };
static const wchar_t *NN_THROWN[] = { L"wooo", L"huh-", L"oh no", L"flying",
    L"whoa", L"i'm a bird", L"AAA?" };
static const wchar_t *NN_LAND[] = { L"ow", L"oh. floor", L"hehe", L"the ground!",
    L"there's the floor", L"oof", L"that was new", L"i'm flat" };
static const wchar_t *NN_GETUP[] = { L"where was i", L"huh", L"hehe", L"i'm okay",
    L"what happened", L"i'm ok probably", L"standing. good." };
static const wchar_t *NN_WAKE[] = { L"huh? who", L"was i asleep", L"oh. hi",
    L"was it a dream", L"huh?" };
static const wchar_t *NN_PET[] = { L"oh...", L"\x2665", L"hehe", L"nice",
    L"that's nice", L"more?", L"warm" };
static const wchar_t *NN_WAVE[] = { L"hi", L"hello?",
    L"oh, hey" };
static const wchar_t *NN_HI[] = { L"huh? hi",
    L"am i here", L"hi i think" };
static const wchar_t *NN_BYE[] = { L"bye...?", L"see you",
    L"ok bye?", L"where do i go" };
static const wchar_t *NN_ZZZ[] = { L"zzz", L"...",
    L"zz... rock", L"mm floor" };
static const wchar_t *NN_WINDOW[] = { L"so high", L"i can see everything",
    L"i'm on a thing", L"it's high", L"whose window" };
static const wchar_t *NN_RIDE[] = { L"wheee", L"we're moving",
    L"it moves", L"whoaa" };
static const wchar_t *NN_STARE[] = { L"...hi?", L"huh?",
    L"do i know you", L"hi?" };
static const wchar_t *NN_HOP[] = { L"boing", L"hehe",
    L"hop?", L"i did a jump" };
static const wchar_t *NN_MORNING[] = { L"is it morning", L"sun!",
    L"bright" };
static const wchar_t *NN_NIGHT[] = { L"is it night", L"stars...",
    L"dark now", L"night i think" };
static const wchar_t *NN_COMFORT[] = { L"are you okay?", L"huh? you fell",
    L"you fell", L"are you ok?", L"floor got you" };
static const wchar_t *NN_TAG[] = { L"tag?", L"you're it?",
    L"you're it? what's it", L"run?" };
static const wchar_t *NN_CATCH[] = { L"got you?", L"tag!",
    L"oh i got you", L"did i win" };
static const wchar_t *NN_TAGEND[] = { L"wait what were we doing", L"i forgot the rules",
    L"done?" };
static const wchar_t *NN_KNOCK[] = { L"oof", L"huh?!",
    L"bonk", L"oh" };
static const wchar_t *NN_HUG[] = { L"hug?", L"oh. hug",
    L"here" };
static const wchar_t *NN_HUGBACK[] = { L"...\x2665", L"hehe",
    L"oh. nice", L"thanks?" };
static const wchar_t *NN_SHOT[] = { L"ow?", L"huh-", L"that hurt", L"what was that",
    L"that hurts", L"why", L"no" };
static const wchar_t *NN_SCARED[] = { L"loud!!", L"huh?!", L"what's that",
    L"i don't like it" };
static const wchar_t *NN_MOURN[] = { L"huh? wake up", L"...?", L"are you sleeping?",
    L"hello? wake up", L"oh no", L"don't sleep there" };
static const wchar_t *NN_REVIVE[] = { L"huh? where am i", L"hi again",
    L"i came back", L"huh. ok" };
static const wchar_t *NN_PATCH[] = { L"oh. thanks", L"nice",
    L"oh, thanks", L"fixed me" };

typedef struct {
    const wchar_t *name;
    int set;
    Lines idle, click, drag, thrown, land, getup, wake, pet, wave, hi, bye, zzz, window, ride, stare, hop, morning, night,
          comfort, tag, catch_, tagend, knock, hug, hugback, shot, scared, mourn, revive, patch;
} CharDef;

#define CHAR_LINES(P) LN(P##_IDLE), LN(P##_CLICK), LN(P##_DRAG), LN(P##_THROWN), LN(P##_LAND), LN(P##_GETUP), LN(P##_WAKE), \
    LN(P##_PET), LN(P##_WAVE), LN(P##_HI), LN(P##_BYE), LN(P##_ZZZ), LN(P##_WINDOW), LN(P##_RIDE), LN(P##_STARE), LN(P##_HOP), \
    LN(P##_MORNING), LN(P##_NIGHT), LN(P##_COMFORT), LN(P##_TAG), LN(P##_CATCH), LN(P##_TAGEND), LN(P##_KNOCK), LN(P##_HUG), LN(P##_HUGBACK), \
    LN(P##_SHOT), LN(P##_SCARED), LN(P##_MOURN), LN(P##_REVIVE), LN(P##_PATCH)

/* ============================================================ Trey: lowercase, plain, a developer; talks like his discord messages */
static const wchar_t *TR_IDLE[] = { L"bro", L"i'm so bored", L"why is it like this", L"where are they", L"wait what", L"i dont even know", L"ok", L"like", L"i know right bro", L"lets just watch something", L"genuinely an ad every 30 seconds", L"why is there no audio", L"bro i'm lazy", L"i dont feel like it", L"what time is it", L"its like 10pm for you right", L"hold on", L"did i save that", L"why wont it work", L"it worked like 5 minutes ago", L"who broke this", L"bro my code is so bad", L"i'll fix it later", L"one sec", L"i need to push this", L"why is my commit like 40 files", L"rip", L"i'm hungry", L"dont check my other repos tho lol", L"div", L"holy", L"wait nvm", L"what even is this error", L"bro its 2am", L"i should sleep", L"whatever i can just do it myself", L"a lot of times bro", L"lol", L"this is taking forever", L"fr", L"no way", L"its fine",
    L"bro what", L"i literally cant", L"im so cooked", L"who opened 40 tabs", L"my wifi is so bad", L"wait let me check", L"that's crazy", L"i'm not even doing anything", L"yo anyone wanna play", L"i should eat something", L"i'll do it tomorrow", L"nah cause why", L"it was a typo", L"works on my machine", L"i think i broke it", L"ok i fixed it", L"no i didn't", L"this is fine", L"ngl im tired", L"bro the fan is so loud", L"i forgot what i was doing", L"one more video", L"ok last one", L"where's my charger", L"it's giving lag", L"i'm lowkey hungry", L"did u star my repo", L"jk unless", L"bro focus", L"we ball", L"mb", L"huh", L"actually nvm", L"that's so real", L"i'm built different. like worse", L"my sleep schedule is gone", L"brb", L"ok back", L"this app is weird", L"i like it tho",
    L"bro my code compiled first try im scared", L"there's no way", L"who pushed to main", L"that was me wasn't it", L"i'm gonna touch grass. tomorrow", L"the ai is cooking", L"the ai is not cooking", L"i need a new chair", L"my back is so old", L"i have 3 percent", L"where's the mute button", L"i'm bored bored", L"yo this window is huge", L"i can see your tabs", L"why is there a github tab open", L"did you follow me yet", L"just saying", L"nah i'm joking", L"unless", L"that's on me", L"bro i'm literally a roblox guy", L"my avatar goes hard", L"i should change my fit", L"hold up", L"lemme think", L"i forgot", L"ok so basically", L"whatever it works", L"don't touch anything", L"it's working don't ask why", L"rip my grades", L"i have homework", L"i'm not doing the homework", L"one game then sleep", L"that's five games", L"chat is this real", L"i'm so hungry bro",
    L"should i do my history assignment or update clockwise", L"now hmm", L"bros been playing clockwise for 24 hours", L"i got my phone and my computer back", L"that's in the next version", L"tell clockwise to fix it", L"ok i'm fixing", L"can you try asking circuit to shoot everyone", L"goodness bro why do you have so many apps", L"oh yeah i mean he suggested your suggestion", L"first one to level 200 gets admin", L"skill issue", L"delete it urself you lazy bum", L"that'd be easier", L"or just normal but adding a mods folder", L"maybe i'll do a separate build for this", L"you can have voice lines too", L"which ver", L"uhh are you sure bro", L"boiiii", L"67 mango chips", L"mango fried chips", L"bro it became disgusting", L"bro why does bubble yum lose flavor so fast now", L"i don't remember", L"use a spoiler tag", L"evil", L"what is it", L"he forwarded it to me", L"the ai is working ❤️‍🩹", L"should i", L"mango is the best fruit don't argue", L"someone send me a mango", L"who wants to test the new build", L"it's not a bug it's in the next version", L"ok who suggested this", L"bro i just fixed that", L"check the mods folder", L"i'll add it when i'm done eating" };
static const wchar_t *TR_CLICK[] = { L"bro", L"what", L"stop lol", L"ow", L"why", L"what do you want", L"my finger slipped", L"hey", L"dude", L"bro stop", L"ok that hurt", L"im busy", L"what is it",
    L"huh", L"yo", L"chill", L"quit it lol", L"why me", L"stoppp", L"ok ok", L"u good?", L"bro what did i do",
    L"what now", L"ok i felt that", L"you're weird", L"bro i'm trying to chill" };
static const wchar_t *TR_DRAG[] = { L"bro put me down", L"bro what", L"wait wait wait", L"why", L"dude", L"let go", L"this is so dumb", L"where are you taking me", L"bro i'm working", L"ok ok ok",
    L"nah nah nah", L"put me back", L"bro this is illegal", L"ok this is high", L"my hair bro", L"im gonna fall",
    L"ok i get it", L"you can let go now", L"bro the height" };
static const wchar_t *TR_THROWN[] = { L"BRO", L"AAAA", L"WHY", L"holy", L"dude no", L"rip", L"WAIT", L"oh no",
    L"NOOO", L"BRUH", L"I CANT", L"HELP", L"MY BAD",
    L"WHY ME" };
static const wchar_t *TR_LAND[] = { L"ow", L"bro", L"ok that hurt", L"why", L"my back", L"rip", L"dude", L"i felt that",
    L"oof", L"im cooked", L"that's crazy", L"pain", L"why bro" };
static const wchar_t *TR_GETUP[] = { L"ok i'm good", L"im fine", L"that hurt lol", L"bro why", L"ok", L"i'm up", L"whatever",
    L"i'm alive", L"lol ok", L"that was wild", L"don't do that again", L"i'm chillin" };
static const wchar_t *TR_WAKE[] = { L"wait what", L"huh", L"what time is it", L"how long was i out", L"i'm up", L"bro", L"ok i'm awake",
    L"huh wha", L"i wasn't sleeping", L"did i miss it", L"yo" };
static const wchar_t *TR_PET[] = { L"ok that's nice", L"lol thanks", L"bro", L"hhahah", L"ok", L"thats kinda nice", L"dont stop", L"aw",
    L"ok W", L"that's lowkey nice", L"keep going ig", L"u real for that", L"hehe",
    L"not gonna lie W", L"ok i'll allow it" };
static const wchar_t *TR_WAVE[] = { L"yo", L"hey", L"sup", L"hi guys",
    L"ayo", L"what's good" };
static const wchar_t *TR_HI[] = { L"yo", L"hey guys", L"sup", L"ok i'm here", L"hey",
    L"i'm back", L"what'd i miss" };
static const wchar_t *TR_BYE[] = { L"ok bye", L"rip", L"gn", L"later", L"i'm out",
    L"cya", L"ight bet" };
static const wchar_t *TR_ZZZ[] = { L"zzz", L"mmm", L"...", L"zzz bro",
    L"zzz... push...", L"mm no" };
static const wchar_t *TR_WINDOW[] = { L"i'm up here lol", L"nice view", L"bro look", L"high up", L"this is my window now",
    L"king of the window", L"bro i'm so high up", L"don't close it" };
static const wchar_t *TR_RIDE[] = { L"bro this is fast", L"wait slow down", L"lol", L"this is dumb",
    L"stopp", L"i'm getting sick", L"bro the window" };
static const wchar_t *TR_STARE[] = { L"bro?", L"what", L"you need something", L"why are you looking at me", L"lol what",
    L"huh??", L"bro stop looking", L"u ok" };
static const wchar_t *TR_HOP[] = { L"bro", L"lol", L"ok", L"wait", L"here we go",
    L"watch this", L"parkour", L"sheesh" };
static const wchar_t *TR_MORNING[] = { L"morning", L"ugh its early", L"gm guys", L"i need coffee",
    L"why am i up", L"morning ig", L"bro it's so early" };
static const wchar_t *TR_NIGHT[] = { L"its so late", L"bro its 12am", L"why am i still awake", L"i should sleep", L"its midnight",
    L"it's 3am bro", L"one more hour", L"i'm not sleeping yet" };
static const wchar_t *TR_COMFORT[] = { L"you good?", L"bro you ok", L"its fine", L"rip", L"its ok dude",
    L"u good bro", L"that looked bad", L"i got u", L"walk it off" };
static const wchar_t *TR_TAG[] = { L"ur it", L"catch me", L"tag lol", L"you're slow",
    L"ur it loser", L"can't catch this" };
static const wchar_t *TR_CATCH[] = { L"got you", L"tag", L"ur it bro", L"too easy",
    L"gottem", L"ez" };
static const wchar_t *TR_TAGEND[] = { L"ok i'm done", L"bro i'm tired", L"ok that was fun", L"gg",
    L"ok i'm cooked", L"rematch later" };
static const wchar_t *TR_KNOCK[] = { L"bro", L"ow", L"watch it", L"hey", L"my bad",
    L"yo", L"my fault", L"bro watch out" };
static const wchar_t *TR_HUG[] = { L"come here lol", L"bro group hug", L"hug", L"ok",
    L"fine come here", L"bro hug" };
static const wchar_t *TR_HUGBACK[] = { L"ok thanks", L"aw", L"lol", L"bro",
    L"real", L"appreciate u", L"ok that's nice" };
static const wchar_t *TR_SHOT[] = { L"BRO", L"ow why", L"what the", L"stop", L"dude stop", L"WHY", L"ow",
    L"CHILL", L"bro why me", L"that actually hurts", L"ur so mean", L"OW", L"stop fr" };
static const wchar_t *TR_SCARED[] = { L"bro stop", L"wait wait", L"no", L"dude what", L"this is not ok",
    L"put it down bro", L"not funny", L"yo chill", L"i'm sorry??" };
static const wchar_t *TR_MOURN[] = { L"no way", L"bro...", L"wake up", L"rip", L"not like this", L"dude",
    L"bro get up", L"nah no way", L"come on man", L"this aint funny" };
static const wchar_t *TR_REVIVE[] = { L"wait what happened", L"i'm back", L"ow", L"huh", L"ok i'm up",
    L"i respawned", L"how long was i gone", L"that was weird" };
static const wchar_t *TR_PATCH[] = { L"thanks bro", L"ok thanks", L"appreciate it", L"ty",
    L"W healer", L"ty ty" };

/* ============================================================ Circuit: lowercase, chill, a doom modder who plays chess; caps when something is wrong */
static const wchar_t *CT_IDLE[] = { L"man why do i feel like i drank an entire queen bottle rn", L"i lowkey love me some project brutality", L"brutal doom is the best mod and i will not be taking questions", L"wait is it my move", L"bro i just need one more mod", L"why is this wad crashing", L"i should stop modding and sleep", L"you left your queen undefended", L"free lunch bro", L"who touched my load order", L"one more map", L"hold on i'm testing something", L"lowkey the pistol start is the best way to play", L"my visor is not a blindfold btw", L"i can see fine", L"did anyone check moddb", L"chess time?", L"bro this bandage itches", L"i'm just vibing", L"gg", L"hmm", L"wait what was i doing",
    L"who wants to run some wads", L"my build is cracked", L"i just installed six mods at once", L"one of them is definitely broken", L"the soundtrack goes hard", L"rip and tear bro", L"knight to f3 type beat", L"i've been theory crafting", L"free lunch is served", L"i can't find my glasses. i don't wear glasses", L"bro the framerate", L"i should back up my saves", L"i will not back up my saves", L"that's a blunder", L"castle your king bro", L"hold on downloading", L"my arm is acting up", L"chill day honestly", L"lowkey need a drink of water", L"doom runs on this probably", L"bet it runs on a toaster", L"i'm so good at this game. lying", L"someone play me", L"gg in advance", L"where's trey",
    L"the wad is loading", L"i'm stuck on map 7", L"that secret was behind the wall obviously", L"hump every wall bro", L"i got three keycards and no door", L"my build order is chaos", L"i love a good shotgun sound", L"chess is just slow doom", L"doom is just fast chess", L"i'm theorizing", L"bro what if the floor is a mod", L"i need more ammo irl", L"someone updated my stuff", L"i hate updates", L"wait that's actually sick", L"peak gaming", L"mid gaming", L"i'm on a win streak of zero", L"check your king safety", L"i hung my queen again", L"that's a fork", L"the pawn did nothing wrong", L"i need snacks and a save point", L"brb alt f4", L"nah i'm kidding", L"lowkey proud of my load order", L"ten more minutes" };
static const wchar_t *CT_CLICK[] = { L"bro", L"what", L"hey", L"ow", L"stop lol", L"why", L"you good?", L"i can see you btw", L"that's my bad arm", L"dude",
    L"huh", L"yo", L"what's good", L"careful", L"i felt that lol", L"not the visor", L"quit",
    L"scanning", L"yes chief" };
static const wchar_t *CT_DRAG[] = { L"bro put me down", L"wait wait", L"where are we going", L"this is not in my load order", L"dude", L"let go lol", L"i can't even see where we're going", L"ok ok ok",
    L"hey hey hey", L"i have a game going", L"my mods", L"put me on a good square", L"too high bro",
    L"unhand the gamer" };
static const wchar_t *CT_THROWN[] = { L"BRO", L"AAAA", L"WAIT", L"HOLY", L"DUDE NO", L"oh no", L"WHY",
    L"CHECK PLEASE", L"NOOO", L"MY SAVES", L"BRUTAL",
    L"NOT THE RUN" };
static const wchar_t *CT_LAND[] = { L"ow", L"bro", L"ok that hurt", L"why", L"my arm", L"i felt that", L"free lunch for the floor",
    L"ouch", L"crashed to desktop", L"that's a corrupted save", L"my back bro", L"critical hit",
    L"lost all my armor" };
static const wchar_t *CT_GETUP[] = { L"i'm good", L"ok i'm fine", L"that hurt lol", L"bro why", L"ok", L"i'm up",
    L"reloading save", L"that was brutal", L"back in it",
    L"still got one hp" };
static const wchar_t *CT_WAKE[] = { L"huh", L"wait what", L"is it my move", L"how long was i out", L"i'm up", L"bro",
    L"huh what", L"is it my turn" };
static const wchar_t *CT_PET[] = { L"ok that's nice", L"lol thanks", L"bro", L"lowkey that's kinda nice", L"aw", L"dont stop",
    L"ok that's chill", L"nice", L"don't stop lol", L"you're a real one",
    L"heal tick", L"W pets" };
static const wchar_t *CT_WAVE[] = { L"yo", L"hey", L"sup", L"hi",
    L"ayy", L"what's up" };
static const wchar_t *CT_HI[] = { L"yo", L"hey guys", L"sup", L"ok i'm here",
    L"circuit's here", L"yo what'd i miss" };
static const wchar_t *CT_BYE[] = { L"later", L"gn", L"ok bye", L"i'm out",
    L"gg go next", L"later bro" };
static const wchar_t *CT_ZZZ[] = { L"zzz", L"mmm", L"...", L"zzz bro",
    L"zz... checkmate...", L"mm mods" };
static const wchar_t *CT_WINDOW[] = { L"nice view", L"bro look", L"high up", L"this is my window now",
    L"high ground", L"sniper spot", L"don't alt tab me" };
static const wchar_t *CT_RIDE[] = { L"bro this is fast", L"wait slow down", L"lol",
    L"lag spike", L"stop it lol" };
static const wchar_t *CT_STARE[] = { L"bro?", L"what", L"you need something", L"lol what",
    L"you analyzing me" };
static const wchar_t *CT_HOP[] = { L"bro", L"lol", L"ok", L"here we go",
    L"rocket jump", L"hup" };
static const wchar_t *CT_MORNING[] = { L"morning", L"ugh its early", L"i need coffee", L"gm",
    L"morning bro", L"i did not sleep" };
static const wchar_t *CT_NIGHT[] = { L"its so late", L"one more map then sleep", L"bro its midnight",
    L"one more level", L"it's so late" };
static const wchar_t *CT_COMFORT[] = { L"you good?", L"its fine", L"its ok dude", L"you left your queen undefended but we move",
    L"you good bro", L"that was a blunder", L"i got you" };
static const wchar_t *CT_TAG[] = { L"ur it", L"catch me", L"tag lol", L"you're slow",
    L"you're it", L"catch these hands. gently",
    L"loot me if you can" };
static const wchar_t *CT_CATCH[] = { L"got you", L"tag", L"ur it bro", L"free lunch",
    L"gotcha", L"forked you" };
static const wchar_t *CT_TAGEND[] = { L"ok i'm done", L"bro i'm tired", L"ok that was fun", L"gg",
    L"i'm out of stamina" };
static const wchar_t *CT_KNOCK[] = { L"bro", L"ow", L"watch it", L"my bad",
    L"friendly fire" };
static const wchar_t *CT_HUG[] = { L"come here lol", L"group hug", L"hug", L"ok",
    L"bro hug", L"c'mere" };
static const wchar_t *CT_HUGBACK[] = { L"ok thanks", L"aw", L"lol", L"bro",
    L"thanks man", L"real" };
static const wchar_t *CT_SHOT[] = { L"BRO", L"ow why", L"what the", L"stop", L"DUDE STOP", L"WHY",
    L"that's not doom bro", L"ow", L"team killer", L"stop lol", L"my health bar", L"medkit please" };
static const wchar_t *CT_SCARED[] = { L"bro stop", L"wait wait", L"no", L"this is not ok", L"DO NOT DO THAT",
    L"whoa put it down", L"not irl bro", L"no no" };
static const wchar_t *CT_MOURN[] = { L"no way", L"bro...", L"wake up", L"not like this", L"worst mistake of my life",
    L"respawn bro", L"get up man", L"press f" };
static const wchar_t *CT_REVIVE[] = { L"wait what happened", L"i'm back", L"ow", L"huh", L"ok i'm up",
    L"iddqd baby", L"respawned" };
static const wchar_t *CT_PATCH[] = { L"thanks bro", L"ok thanks", L"appreciate it", L"ty",
    L"medkit W", L"thanks" };

/* ============================================================ Pierre: sleepy and slow, "..." everywhere, says bonjour, loves sandwiches and emulating games */
static const wchar_t *PE_IDLE[] = { L"im bored...", L"im going to emulate some games", L"bonjour", L"im hungry for some sandwich...", L"i know what we're going to do today!", L"hmmm...", L"what should we do...", L"i could go for a sandwich", L"maybe a nap...", L"bonjour bonjour", L"i wonder if the emulator works", L"its so quiet...", L"im bored... again", L"sandwich time?", L"oh... hello there", L"mmm... nothing to do", L"i think i'll just stand here", L"a little emulation never hurt anyone",
    L"i beat level three...", L"my controller is sticky...", L"bonjour little window...", L"do we have cheese...", L"i could eat a baguette...", L"the save file is gone... sad", L"i have a great idea... i forgot it", L"so soft today...", L"maybe later...", L"im fluffing around...", L"who wants to play games...", L"hmm sandwich with pickles...", L"its cozy here...", L"i yawned...", L"merci for existing...", L"what a slow day...", L"i like slow days...", L"retro games are best...", L"bonsoir... or bonjour...", L"im counting my fluff...",
    L"i cleaned my controller... a little", L"the pixels are pretty...", L"maybe soup today...", L"my tail is extra fluffy...", L"i hum when i wait...", L"there is a crumb on my nose...", L"i love a quiet afternoon...", L"one day i finish a game...", L"that day is not today...", L"bread is a good friend...", L"cheese also...", L"i wonder what you do all day...", L"merci for the company...", L"i could sit here forever...", L"the cursor is my friend...", L"sometimes i just float...", L"a tiny nap... very tiny" };
static const wchar_t *PE_CLICK[] = { L"hm?", L"oh... bonjour", L"yes?", L"hehe...", L"what is it...", L"poke...", L"mm?", L"that tickles a little",
    L"oui?...", L"eh...", L"soft poke...", L"hello again...", L"hehe bonjour",
    L"that was my cheek...", L"yes mon ami?" };
static const wchar_t *PE_DRAG[] = { L"oh... im floating", L"bonjour from up here", L"where are we going...", L"this is fine...", L"wheee... slowly", L"mm... okay",
    L"up up... slowly", L"merci for the ride...", L"my sandwich stayed...", L"ooh...",
    L"i trust you... mostly" };
static const wchar_t *PE_THROWN[] = { L"oh no", L"AAAA", L"non non non", L"wait...", L"bonjour?!", L"ohhh",
    L"sacre bleu", L"ahhh...", L"bye bye floor" };
static const wchar_t *PE_LAND[] = { L"oof...", L"ow... bonjour", L"that was... something", L"my fluff...", L"mm... ow",
    L"thud...", L"ouchie...", L"not very soft...", L"my nose..." };
static const wchar_t *PE_GETUP[] = { L"im okay...", L"just a little fluffy dust", L"ok... up", L"bonjour again",
    L"im okay... merci", L"that was a lot...", L"fluff intact..." };
static const wchar_t *PE_WAKE[] = { L"hm? oh...", L"five more minutes...", L"bonjour...", L"i was dreaming of sandwiches",
    L"mm... is it lunch...", L"i was dreaming of bread...", L"bonjour?" };
static const wchar_t *PE_PET[] = { L"oh... thats nice", L"mmm... fluffy", L"hehe...", L"more please...", L"bonjour friend",
    L"mm... nice...", L"merci...", L"so comfy...",
    L"again... merci" };
static const wchar_t *PE_WAVE[] = { L"bonjour", L"hello...", L"hi hi",
    L"bonjour!", L"salut..." };
static const wchar_t *PE_HI[] = { L"bonjour", L"oh hello", L"i know what we're going to do today!",
    L"i have arrived... with snacks", L"hello friends..." };
static const wchar_t *PE_BYE[] = { L"au revoir", L"bye bye...", L"see you...",
    L"au revoir...", L"bedtime for me..." };
static const wchar_t *PE_ZZZ[] = { L"zzz...", L"mmm... sandwich...", L"zzz",
    L"baguette... zz", L"zz... level four" };
static const wchar_t *PE_WINDOW[] = { L"nice view...", L"bonjour from up here", L"i live here now",
    L"nice and high...", L"a good picnic spot...", L"please dont close it..." };
static const wchar_t *PE_RIDE[] = { L"wheee... slow down", L"oh... this is fast", L"mm... ok",
    L"too wobbly...", L"im getting seasick..." };
static const wchar_t *PE_STARE[] = { L"...bonjour?", L"hm?", L"do you want a sandwich", L"you're staring...",
    L"you want a sandwich?...", L"bonjour...?" };
static const wchar_t *PE_HOP[] = { L"hup...", L"here we go", L"oh...",
    L"little hop...", L"hup la" };
static const wchar_t *PE_MORNING[] = { L"bonjour! its morning", L"good morning... sandwich?", L"mm... morning",
    L"bonjour sunshine...", L"breakfast time..." };
static const wchar_t *PE_NIGHT[] = { L"its late... bonjour goodnight", L"im sleepy...", L"time for bed...",
    L"bonne nuit soon...", L"so late..." };
static const wchar_t *PE_COMFORT[] = { L"its okay... have a sandwich", L"there there...", L"bonjour... its alright",
    L"are you okay...", L"have a bite of this..." };
static const wchar_t *PE_TAG[] = { L"catch me... slowly", L"tag...", L"youre it",
    L"you are it... slowly", L"catch me... please not fast" };
static const wchar_t *PE_CATCH[] = { L"got you... eventually", L"tag!", L"youre it...",
    L"got you... hehe", L"oh i did it" };
static const wchar_t *PE_TAGEND[] = { L"ok... im tired", L"that was fun...", L"time for a sandwich",
    L"too much running...", L"snack break..." };
static const wchar_t *PE_KNOCK[] = { L"oh... sorry", L"oof", L"bonjour?",
    L"oh pardon...", L"careful..." };
static const wchar_t *PE_HUG[] = { L"come here... fluffy hug", L"hug...", L"group hug...",
    L"soft hug...", L"come here mon ami..." };
static const wchar_t *PE_HUGBACK[] = { L"mmm... thanks", L"aw...", L"bonjour",
    L"merci...", L"so warm..." };
static const wchar_t *PE_SHOT[] = { L"ow...", L"why...", L"non", L"ouch...",
    L"ow... why...", L"that hurts a lot...", L"non...", L"please stop..." };
static const wchar_t *PE_SCARED[] = { L"oh no...", L"please stop...", L"non non",
    L"oh no no...", L"put it away... please" };
static const wchar_t *PE_MOURN[] = { L"oh no...", L"wake up...", L"bonjour...? please", L"...no",
    L"wake up mon ami...", L"i saved you a sandwich...", L"please..." };
static const wchar_t *PE_REVIVE[] = { L"oh... hello again", L"im back...", L"bonjour...", L"what did i miss",
    L"oh... bonjour again", L"was that a nap..." };
static const wchar_t *PE_PATCH[] = { L"merci...", L"thank you...", L"oh thanks",
    L"merci beaucoup...", L"much better..." };

/* ============================================================ Rock: cheerful, polite exclamations, endlessly plugs his own OS "RockOS" (which is not good) */
static const wchar_t *RK_IDLE[] = { L"Atleast RockOS is better then this!", L"You know, Plaayerz's OS isn't that good!", L"This is worse then the time i had to deal with Wiztale!", L"I know RockOS Slate 1.10 isn't out yet, but it will be soon!", L"RockOS is the best OS ever, you should try it!", L"Have you heard about RockOS?", L"RockOS never crashes! ...well, almost never!", L"I'm working on RockOS right now!", L"Windows? Mac? Linux? RockOS beats them all!", L"RockOS Slate is going to change everything!", L"Somebody told me RockOS is bad. They're wrong!", L"Did i mention RockOS?", L"RockOS boots in only... a few minutes! That's fast!", L"One day everyone will use RockOS!", L"I'll fix that RockOS bug later!", L"Plaayerz's OS could never!", L"Wiztale was a nightmare, but RockOS is perfect!", L"It's cold in here, good thing RockOS is hot!",
    L"RockOS boots in no time!", L"My parka is very warm today!", L"I should write the RockOS manual!", L"Has anyone seen my keyboard?", L"RockOS has a brand new wallpaper!", L"I fixed one bug and found three!", L"Wiztale was a long week!", L"You could dual boot, you know!", L"I will ask Kai to test it!", L"Playerz still won't try it!", L"The terminal is my happy place!", L"Compiling... still compiling...", L"My boots are squeaky!", L"RockOS Slate will be amazing!", L"I need cocoa!", L"Who wants a beta copy?", L"This desktop could use RockOS!",
    L"The fans in RockOS are very quiet!", L"I drew a new logo!", L"Nobody has asked about the changelog yet!", L"Ask me about the changelog!", L"I fixed the taskbar! Mine, not yours!", L"Winter is the best coding weather!", L"I have seventeen open terminals!", L"One of them is important!", L"Version numbers are very serious!", L"I don't copy Playerz, Playerz copies me!", L"My installer has a progress bar now!", L"It only lies a little!", L"The kernel and I had a talk!", L"Snow boots indoors? Always!", L"I should sleep but the build!",
    L"Sayori from DDLC is the best character ever, no contest!", L"Have you heard about Sayori?", L"Sayori is literal sunshine!", L"Did i mention Sayori?", L"Sayori is the best girl in the whole Literature Club!", L"Best vice president ever! It's Sayori!", L"Sayori's bow is the best bow ever designed!", L"Nobody writes poems like Sayori!", L"Somebody told me Sayori isn't the best. They're wrong!", L"Monika? Yuri? Natsuki? Sayori beats them all!", L"The RockOS wallpaper is Sayori now!", L"Sayori deserves all the cookies in the world!", L"One day everyone will love Sayori!", L"I would replay DDLC just to say hi to Sayori!", L"Sayori would love RockOS, i just know it!", L"Sayori is so kind! She cares about everyone!", L"Sayori oversleeps and she's STILL the best!", L"I'm naming RockOS Slate 1.11 after Sayori!", L"Every desktop needs a picture of Sayori!", L"I wrote a poem for Sayori! It's mostly exclamation marks!", L"Everything i know about friendship, i learned from Sayori!" };
static const wchar_t *RK_CLICK[] = { L"Hey! That's not in RockOS!", L"Please don't, i'm busy with RockOS!", L"Ow! RockOS would never let you do that!", L"What is it?", L"Hm? Want to try RockOS?", L"Stop it! I'm compiling!", L"Hey!",
    L"One moment, compiling!", L"Yes? Bug report?", L"Careful, I'm typing!", L"Hey, that tickles!",
    L"Is this a support ticket?", L"I'm right here!",
    L"Hey! Sayori would never poke me!", L"Hm? Want to hear about Sayori?", L"Please don't, i'm reading Sayori's poem!", L"Ask me who the best DDLC character is! It's Sayori!" };
static const wchar_t *RK_DRAG[] = { L"Put me down! I have a RockOS update!", L"Wait, my RockOS files!", L"This is worse then Wiztale!", L"Where are we going?!", L"Careful, my parka!",
    L"My build is running!", L"Gently, gently!", L"Put me near a charger!", L"I did not approve this!",
    L"Unmount me safely!",
    L"Wait, my Sayori poster!", L"Put me down! I have a Sayori appreciation meeting!" };
static const wchar_t *RK_THROWN[] = { L"AAAA!", L"RockOS can't save me!", L"This is worse then Wiztale!", L"WAIT!", L"Not the boots!",
    L"KERNEL PANIC!", L"My build!", L"NOOO!",
    L"DATA LOSS!",
    L"SAYORI WOULD CATCH ME!" };
static const wchar_t *RK_LAND[] = { L"Ow! RockOS would've caught me!", L"Ouch!", L"That's a bug!", L"My parka!", L"Ow, i'm okay!",
    L"Segfault in my knees!", L"That crashed me!", L"I'll file a bug!", L"Oof, rebooting!",
    L"Ow! Sayori would've asked if i'm okay!" };
static const wchar_t *RK_GETUP[] = { L"I'm okay! RockOS makes me tough!", L"Phew, i'm fine!", L"That was nothing!", L"Okay, back to RockOS!",
    L"Rebooted!", L"All systems fine!", L"Still better then Wiztale!",
    L"I'm okay! What would Sayori do? Smile!", L"Up again! For Sayori!" };
static const wchar_t *RK_WAKE[] = { L"I was dreaming about RockOS!", L"Huh? Is RockOS done?", L"Five more minutes of coding!", L"Oh! I'm up!",
    L"Did the build finish?", L"I wasn't sleeping!", L"Huh? RockOS?",
    L"I was dreaming about the Literature Club! Sayori was there!", L"Sayori oversleeps too, so it's fine!", L"Huh? Is Sayori here?" };
static const wchar_t *RK_PET[] = { L"Aw, thanks!", L"That's nice! Almost as nice as RockOS!", L"Hehe!", L"You're a RockOS fan, right?", L"Thank you!",
    L"Oh, thank you!", L"That's very nice!", L"RockOS approves!",
    L"Mmm, five stars!", L"Don't stop, user!",
    L"Hehe! Almost as nice as Sayori!", L"You're a Sayori fan, right?", L"Sayori approves!" };
static const wchar_t *RK_WAVE[] = { L"Hi! Try RockOS!", L"Hello!", L"Hey there!",
    L"Hi hi!",
    L"Hi! Sayori says hi too!" };
static const wchar_t *RK_HI[] = { L"Hi! Have you heard of RockOS?", L"Hello everyone!", L"I'm here! RockOS is here too!",
    L"Rock is here!", L"Did you install it yet?",
    L"Hi! Have you heard of Sayori?", L"I'm here! Who wants to talk about Sayori?" };
static const wchar_t *RK_BYE[] = { L"Bye! Try RockOS!", L"See you!", L"Goodbye!",
    L"Shutting down!", L"Bye, try RockOS!",
    L"Bye! Remember, Sayori is the best!", L"I'm off to the Literature Club! Bye!" };
static const wchar_t *RK_ZZZ[] = { L"zzz... RockOS...", L"zzz", L"mmm... Slate 1.10...",
    L"zz... kernel...", L"mm... Slate...",
    L"zzz... Sayori... best girl...", L"mmm... cinnamon buns...", L"zzz... Literature Club..." };
static const wchar_t *RK_WINDOW[] = { L"Nice view! RockOS has nice views too!", L"I can see my house from here!", L"Up high!",
    L"Nice window! RockOS has nicer!", L"Great view from here!",
    L"Nice view! Sayori would love it!", L"I can see the Literature Club from here!" };
static const wchar_t *RK_RIDE[] = { L"Wow, faster then RockOS boots!", L"Slow down!", L"Whee!",
    L"Stop moving the window!", L"My stomach!",
    L"Wow, faster then Sayori running late for school!" };
static const wchar_t *RK_STARE[] = { L"Is something wrong with my RockOS?", L"Why are you staring?", L"Do you want a RockOS demo?",
    L"Interested in RockOS?", L"Yes?",
    L"Do you want to hear why Sayori is the best?", L"Is it about Sayori? I have time!", L"Yes, this is my Sayori face!" };
static const wchar_t *RK_HOP[] = { L"Hup!", L"Here goes!", L"Okay!",
    L"Upgrade!" };
static const wchar_t *RK_MORNING[] = { L"Good morning! Time for RockOS!", L"It's so early!", L"Morning!",
    L"Good morning! Time to code!", L"Cocoa first!",
    L"Good morning! Sayori is still asleep, probably!" };
static const wchar_t *RK_NIGHT[] = { L"It's late, but RockOS never sleeps!", L"I should sleep...", L"Just one more commit!",
    L"One more commit!", L"It is very late!",
    L"One more page of Sayori's poems, then bed!" };
static const wchar_t *RK_COMFORT[] = { L"It's okay! RockOS will help!", L"Don't worry!", L"It's fine, it's fine!",
    L"Are you okay?", L"Want cocoa?", L"I'll patch you up!",
    L"It's okay! Sayori says everyone deserves to be happy!" };
static const wchar_t *RK_TAG[] = { L"You're it!", L"Catch me!", L"Tag!",
    L"Catch me, user!" };
static const wchar_t *RK_CATCH[] = { L"Got you!", L"Tag, you're it!", L"Too slow, even for Plaayerz's OS!",
    L"Caught like a bug!" };
static const wchar_t *RK_TAGEND[] = { L"Okay, i'm tired!", L"That was fun!", L"Back to RockOS now!",
    L"Out of memory!", L"Good game!",
    L"Okay, back to telling everyone about Sayori!" };
static const wchar_t *RK_KNOCK[] = { L"Hey, watch it!", L"Ow!", L"Sorry!",
    L"Watch out!", L"Hey!" };
static const wchar_t *RK_HUG[] = { L"Come here!", L"Group hug!", L"Hug! It's cold!",
    L"A warm parka hug!" };
static const wchar_t *RK_HUGBACK[] = { L"Thanks!", L"Aw!", L"Warm!",
    L"Thank you!", L"So nice!" };
static const wchar_t *RK_SHOT[] = { L"Ow! Why?!", L"Stop it!", L"That's not in RockOS!", L"Hey!",
    L"Ow! That's not patched!", L"Stop that!", L"My parka!", L"Critical error!",
    L"Sayori would be so disappointed in you!" };
static const wchar_t *RK_SCARED[] = { L"Please stop!", L"Wait, wait!", L"This is worse then Wiztale!",
    L"Put that away!", L"Not in RockOS!",
    L"Sayori, help!" };
static const wchar_t *RK_MOURN[] = { L"No...", L"Wake up!", L"RockOS can't fix this...", L"Please...",
    L"Please reboot...", L"Come on, wake up!", L"This is worse then anything...",
    L"Even Sayori can't cheer me up now..." };
static const wchar_t *RK_REVIVE[] = { L"Huh? What happened?", L"I'm back!", L"Ow...", L"Did RockOS crash?",
    L"System restored!", L"I'm back online!",
    L"I'm back! Did somebody tell Sayori?" };
static const wchar_t *RK_PATCH[] = { L"Thanks! Like a RockOS patch!", L"Thank you!", L"Much better!",
    L"Hotfix applied!",
    L"Thanks! You're almost as kind as Sayori!" };

/* ============================================================ Kai: a protogen, mixes English / Japanese / Chinese, mentions getting Spawnsaken, neutral on the X drama */
static const wchar_t *KA_IDLE[] = { L"Well, as you might know, I am great on English but also, 日本語の素晴らしいところです", L"中文是我的老师教我的。", L"日本語、話せますよ！", L"Well, as you might you know that, I speak a few languages", L"I got Spawnsaken once. Long story.", L"Spawnsaken again... classic.", L"The drama on X? I'm neutral, honestly.", L"Not my business, I stay neutral about the X drama.", L"你好！今天怎么样？", L"今日はいい天気ですね", L"My English is great, mostly.", L"Sometimes I mix languages, sorry... すみません", L"Spawnsaken happens to the best of us.", L"我的老师很厉害。", L"I'm a protogen, by the way. The visor is real.", L"ちょっと疲れた...", L"Well, I have opinions. Neutral ones.", L"How do you say this in Chinese? 我知道！",
    L"今日はいい天気ですね。", L"我们玩什么？", L"I could practise more Japanese.", L"My visor needs cleaning.", L"Honestly, I stay out of it.", L"你吃饭了吗？", L"少し眠いです。", L"Tea would be lovely.", L"Rock showed me Slate again.", L"I only read the drama, I never post.", L"Languages are fun, you should try.", L"今なん時ですか？", L"这个窗口很大。", L"My tail is charging.", L"Let's be calm today.", L"Spawnsaken is behind me now.",
    L"外面下雨吗？", L"お腹がすきました。", L"I learned a new word today.", L"这个词很难。", L"Everyone argues, I drink tea.", L"I have no opinion. Officially.", L"もうすぐ週末ですね。", L"我喜欢安静。", L"My ears can hear your fan.", L"一緒に勉強しますか？", L"I can translate, no charge.", L"这里很舒服。", L"It has been a long week.", L"静かですね。", L"I am charging, please wait." };
static const wchar_t *KA_CLICK[] = { L"Hm? こんにちは", L"你好？", L"Yes? How can I help?", L"Please don't poke the visor.", L"あっ！", L"Ow, careful with the ears!", L"What do you need?",
    L"はい？", L"什么事？", L"Yes, hello.", L"Gently, please.",
    L"是我。", L"なんですか？" };
static const wchar_t *KA_DRAG[] = { L"Wait, 待って！", L"Put me down, please!", L"えっ、どこへ？", L"This is worse then Spawnsaken!", L"我的耳朵！",
    L"下ろしてください！", L"Not by the tail!", L"我们去哪儿？", L"Oh, we are flying.",
    L"轻一点！", L"Carefully, please!" };
static const wchar_t *KA_THROWN[] = { L"うわあ！", L"啊啊啊！", L"AAAA!", L"Not again!", L"Spawnsaken!",
    L"きゃあ！", L"救命！", L"Waaah!" };
static const wchar_t *KA_LAND[] = { L"いたい...", L"Ow! 好痛！", L"That hurt, honestly.", L"My ears...", L"Ouch, mostly fine.",
    L"痛い！", L"哎呀！", L"That was rough.",
    L"Ah, my tail." };
static const wchar_t *KA_GETUP[] = { L"大丈夫です！", L"我没事！", L"I'm fine, I'm fine.", L"Okay, back up.",
    L"大丈夫です。", L"I am fine, thank you.", L"没事没事。" };
static const wchar_t *KA_WAKE[] = { L"ん...？", L"Huh? 怎么了？", L"Five more minutes...", L"Oh, good morning. おはよう",
    L"おはよう…？", L"我睡着了吗？", L"Oh, hello." };
static const wchar_t *KA_PET[] = { L"Thank you! ありがとう", L"谢谢！", L"Mm, that's nice.", L"The fluff is real, yes.", L"Hehe.",
    L"ありがとう。", L"好舒服。", L"That is nice.",
    L"もう少し。", L"可以继续。" };
static const wchar_t *KA_WAVE[] = { L"こんにちは！", L"你好！", L"Hello!",
    L"やあ！", L"嗨！" };
static const wchar_t *KA_HI[] = { L"Hello, everyone! みなさん、こんにちは", L"大家好！", L"Hi, I'm Kai.",
    L"ただいま！" };
static const wchar_t *KA_BYE[] = { L"さようなら！", L"再见！", L"Goodbye!",
    L"またね！" };
static const wchar_t *KA_ZZZ[] = { L"zzz... 眠い...", L"mmm... 好困...", L"zzz",
    L"すやすや…", L"呼噜…" };
static const wchar_t *KA_WINDOW[] = { L"いい眺め！", L"风景很好。", L"Nice view up here.",
    L"这里很高！" };
static const wchar_t *KA_RIDE[] = { L"速い！", L"太快了！", L"Whoa, slow down!",
    L"揺れる！", L"Please hold still!" };
static const wchar_t *KA_STARE[] = { L"Is something on my visor?", L"何ですか？", L"你在看什么？",
    L"どうしました？", L"看什么呢？" };
static const wchar_t *KA_HOP[] = { L"よいしょ！", L"走吧！", L"Here we go.",
    L"えいっ！", L"跳！" };
static const wchar_t *KA_MORNING[] = { L"おはようございます！", L"早上好！", L"Good morning!" };
static const wchar_t *KA_NIGHT[] = { L"おやすみなさい", L"晚安。", L"It's late, honestly.",
    L"おやすみ、そろそろ。", L"该睡觉了。" };
static const wchar_t *KA_COMFORT[] = { L"大丈夫、大丈夫", L"没关系的。", L"It's okay, really.",
    L"大丈夫ですか？", L"别担心。", L"I am here." };
static const wchar_t *KA_TAG[] = { L"鬼ごっこ！", L"来追我吧！", L"Tag, you're it!",
    L"鬼さんこちら！", L"来追我！" };
static const wchar_t *KA_CATCH[] = { L"つかまえた！", L"抓到你了！", L"Got you!" };
static const wchar_t *KA_TAGEND[] = { L"疲れた...", L"好累...", L"That was fun!",
    L"疲れました。", L"不玩了。" };
static const wchar_t *KA_KNOCK[] = { L"あっ、ごめん！", L"对不起！", L"Oops, sorry.",
    L"すみません！", L"小心！" };
static const wchar_t *KA_HUG[] = { L"ハグしよう！", L"抱一下！", L"Group hug!",
    L"ぎゅー！", L"抱抱！" };
static const wchar_t *KA_HUGBACK[] = { L"ありがとう", L"谢谢", L"Aw, thanks.",
    L"温かいですね。", L"谢谢你。" };
static const wchar_t *KA_SHOT[] = { L"痛い！", L"好痛！", L"Ow! Why?!", L"やめて！",
    L"痛いです！", L"别打了！", L"Please stop!", L"ひどい…" };
static const wchar_t *KA_SCARED[] = { L"やめて、お願い！", L"请不要！", L"Please stop!",
    L"それは危ないです！", L"放下它！" };
static const wchar_t *KA_MOURN[] = { L"そんな...", L"不会吧...", L"No... wake up.",
    L"起きてください…", L"不要…", L"Wake up, please." };
static const wchar_t *KA_REVIVE[] = { L"あれ...？", L"我回来了。", L"Huh? What happened?",
    L"戻りました！" };
static const wchar_t *KA_PATCH[] = { L"ありがとう！", L"谢谢你！", L"Thank you!",
    L"助かりました。", L"谢谢！" };

/* ============================================================ Playerz: casual, no punctuation, CEO of DEXOS; talks about Rock (RockOS) and AI stuff */
static const wchar_t *PZ_IDLE[] = { L"Hey Chat", L"It knows warrior cats", L"It knows niche fandoms", L"It got it correct", L"Singus made it", L"Who's that", L"Is that their kid", L"Rock thinks RockOS is the best OS ever", L"I asked the AI about RockOS and it was honest", L"The AI said RockOS is... interesting", L"DEXOS is better than RockOS", L"Rock told me about RockOS again", L"The AI knows more fandoms than me", L"I should ask the AI about this", L"The AI wrote half of this", L"Rock, no", L"AI can't fix RockOS", L"See", L"a", L"Rock has a new update for RockOS apparently", L"Is the AI actually smart or is it just guessing", L"Rock asked the AI to review RockOS. It went quiet", L"I'm too tired to write dialogue so the AI can do it", L"The AI got the cat one right too", L"CEO of DEXOS, that's me",
    L"The AI knows this one too", L"I tested it on warrior cats again", L"Singus would like this", L"My crown is crooked", L"Who drew that", L"Is that a new window", L"I know that fandom", L"Rock will say RockOS", L"The cat is thinking", L"DEXOS has a better dock", L"I asked and it said maybe", L"That is their kid right", L"It is quiet", L"I found another niche one", L"The cat wants a nap", L"Let me check with the AI", L"Nobody knows this reference",
    L"The AI got one wrong today", L"It was still honest", L"I corrected it", L"It said sorry", L"I accept", L"Rock is typing somewhere", L"My cat ears are warm", L"I collect crowns. I have one", L"Singus is busy", L"What is that fandom", L"I will look it up", L"Actually I knew it", L"The cat is judging", L"There is a sunbeam somewhere", L"I want to sit on that window", L"This screen is big for a cat", L"Mew" };
static const wchar_t *PZ_CLICK[] = { L"Hey Chat", L"What", L"Hm", L"Don't poke the cat", L"Hello", L"Yes", L"Who's that", L"See",
    L"Why", L"Yes what", L"The cat heard you", L"Hey", L"Careful",
    L"The cat noticed", L"Again" };
static const wchar_t *PZ_DRAG[] = { L"Put me down", L"Wait, my crown", L"The cat is falling", L"Where are we going", L"Rock did this",
    L"The crown is slipping", L"Put the cat down", L"This is high", L"Who is doing this",
    L"Cats do not fly" };
static const wchar_t *PZ_THROWN[] = { L"AAAA", L"The cat", L"Not my crown", L"WAIT", L"Rock!",
    L"The crown", L"NOOO", L"Singus help" };
static const wchar_t *PZ_LAND[] = { L"Ow", L"My crown", L"The cat landed better than me", L"Ow ow", L"I'm fine",
    L"Cat landing failed", L"My tail", L"That hurt the cat", L"Oof",
    L"I meant to" };
static const wchar_t *PZ_GETUP[] = { L"I'm good", L"Okay", L"My daisies", L"Alright",
    L"The crown survived", L"Still a cat", L"I am okay" };
static const wchar_t *PZ_WAKE[] = { L"Huh", L"I was dreaming about RockOS", L"Who's that", L"Five more minutes",
    L"What did the AI say", L"Who is it", L"I am up" };
static const wchar_t *PZ_PET[] = { L"Thanks", L"That's nice", L"The cat likes it too", L"Okay",
    L"The cat approves", L"Nice", L"Do that again", L"Purr",
    L"The crown allows it", L"Good hand" };
static const wchar_t *PZ_WAVE[] = { L"Hey Chat", L"Hey", L"Hello", L"Sup",
    L"Hi", L"Hello there" };
static const wchar_t *PZ_HI[] = { L"Hey Chat", L"Hey, it's Playerz", L"Hello", L"I'm here",
    L"The cat is back", L"It knows I'm here" };
static const wchar_t *PZ_BYE[] = { L"Bye", L"See you", L"Later",
    L"The cat leaves" };
static const wchar_t *PZ_ZZZ[] = { L"zzz", L"mmm", L"zzz RockOS",
    L"purr... zz", L"warrior... zz" };
static const wchar_t *PZ_WINDOW[] = { L"Nice view", L"I can see the cat from here", L"High up",
    L"Cats like high places", L"This is the cat tree" };
static const wchar_t *PZ_RIDE[] = { L"Fast", L"Slow down", L"Okay",
    L"Stop the window", L"The cat hates this" };
static const wchar_t *PZ_STARE[] = { L"Who's that", L"What", L"Is that their kid",
    L"Do you know me" };
static const wchar_t *PZ_HOP[] = { L"Hup", L"Okay", L"Here",
    L"Pounce", L"Cat jump" };
static const wchar_t *PZ_MORNING[] = { L"Morning", L"Too early", L"I need to ask the AI something",
    L"The cat wants food" };
static const wchar_t *PZ_NIGHT[] = { L"It's late", L"I'm too tired", L"Rock is still talking about RockOS",
    L"Cats are awake now", L"It is late" };
static const wchar_t *PZ_COMFORT[] = { L"You good", L"It's fine", L"It happens",
    L"Are you okay", L"The cat will sit here", L"That looked bad" };
static const wchar_t *PZ_TAG[] = { L"You're it", L"Catch me", L"Tag",
    L"You are it", L"Chase the cat" };
static const wchar_t *PZ_CATCH[] = { L"Got you", L"Tag", L"You're it",
    L"Caught you", L"The cat wins" };
static const wchar_t *PZ_TAGEND[] = { L"I'm tired", L"That was fun", L"Okay",
    L"The cat is done", L"No more" };
static const wchar_t *PZ_KNOCK[] = { L"Hey", L"Ow", L"Sorry",
    L"Watch the crown" };
static const wchar_t *PZ_HUG[] = { L"Come here", L"Group hug", L"Hug",
    L"Cat hug" };
static const wchar_t *PZ_HUGBACK[] = { L"Thanks", L"Okay", L"Nice",
    L"Purr" };
static const wchar_t *PZ_SHOT[] = { L"Ow", L"Hey", L"Why", L"Stop",
    L"Ow why", L"Not the cat", L"Stop it", L"That hurts" };
static const wchar_t *PZ_SCARED[] = { L"Stop", L"Wait", L"No",
    L"Put it down", L"The cat hides" };
static const wchar_t *PZ_MOURN[] = { L"No", L"Wake up", L"Rock, help",
    L"This is not funny", L"The cat is waiting" };
static const wchar_t *PZ_REVIVE[] = { L"What happened", L"I'm back", L"Ow",
    L"Nine lives", L"I am back" };
static const wchar_t *PZ_PATCH[] = { L"Thanks", L"Appreciate it", L"Okay",
    L"Thank you", L"The cat is fixed" };

/* ============================================================ Dew: a devil duck on a Got Milk? visor, chocolate milk in hand; blunt and rude, lowercase; "please go away", "dumbass", brags about their aura */
static const wchar_t *DW_IDLE[] = { L"what the hell are you doing dumbass", L"please go away", L"they call me dew, the best auraful trust me.", L"i have so much aura it's unreal", L"chocolate milk is the best milk, fight me", L"i have a devil duck on my head and i still win", L"go away", L"aura check: passed", L"dumbass", L"what are you looking at", L"don't talk to me", L"i'm the best, trust me", L"my aura is better than yours", L"talk to me when you have aura", L"ugh", L"stop staring", L"i'm dew, i drink chocolate milk, don't touch me", L"purple is the best color, fight me", L"who let you in here", L"aura. just aura.", L"i'm busy being auraful", L"leave me alone",
    L"i'm literally the main character", L"touch the duck and see what happens", L"touch my scarf and die", L"the duck is judging all of you", L"the duck likes me more than you", L"i could run this whole desktop", L"aura farming rn", L"don't breathe near my milk", L"i never beg", L"strawberry milk is overrated", L"i'm so bored it hurts my aura", L"got milk?", L"go alphabetize something", L"bishops walk weird", L"oat milk is not real milk", L"i'm carrying this whole desktop", L"leave me alone, please", L"you wouldn't get it",
    L"i've been standing here being perfect", L"someone should get the duck a crown", L"you call that aura", L"i'd finish that carton in four", L"i only respect right angles", L"go drink some milk", L"no one asked", L"my eyes are up here, dumbass", L"the aura is loading", L"stop copying my stance", L"that fox is too cheerful", L"that clock stutters", L"i'm not lonely, shut up", L"if you're bored go be bored elsewhere", L"milk is easy. people are hard" };
static const wchar_t *DW_CLICK[] = { L"what the hell are you doing dumbass", L"go away", L"don't touch the duck", L"what", L"ugh", L"please go away",
    L"stop that dumbass", L"hands off", L"try that again", L"are you serious", L"go away please", L"no",
    L"what do you want now", L"ugh, again" };
static const wchar_t *DW_DRAG[] = { L"what the hell are you doing dumbass", L"put me down", L"please go away", L"i swear", L"not the scarf",
    L"i only drink chocolate", L"put me on a window", L"this is illegal", L"you're so dead",
    L"unhand me" };
static const wchar_t *DW_THROWN[] = { L"DUMBASS", L"WHAT THE HELL", L"AAAA", L"PUT ME DOWN", L"MY AURA",
    L"NOT THE DUCK", L"I HATE THIS", L"DUMBASS NO" };
static const wchar_t *DW_LAND[] = { L"ow, dumbass", L"my milk", L"my aura", L"ow", L"that hurt",
    L"my base chipped", L"that's coming out of your pocket", L"seriously", L"ugh my aura" };
static const wchar_t *DW_GETUP[] = { L"i'm fine", L"whatever", L"still auraful", L"ugh",
    L"still the best", L"i didn't feel that", L"don't look at me" };
static const wchar_t *DW_WAKE[] = { L"what", L"go away", L"five more minutes", L"who woke me",
    L"what, dumbass", L"i was not asleep" };
static const wchar_t *DW_PET[] = { L"...fine", L"don't tell anyone", L"ok that's nice", L"please go away... no wait", L"mm",
    L"...don't stop", L"you saw nothing", L"fine. allowed", L"that's aura",
    L"...left a bit" };
static const wchar_t *DW_WAVE[] = { L"sup", L"what", L"hey",
    L"yeah hi" };
static const wchar_t *DW_HI[] = { L"they call me dew", L"it's dew", L"yeah it's me",
    L"dew and the duck have arrived", L"bow. the duck demands it" };
static const wchar_t *DW_BYE[] = { L"finally", L"bye", L"go away",
    L"don't call me" };
static const wchar_t *DW_ZZZ[] = { L"zzz", L"mmm", L"zzz aura",
    L"zz dumbass", L"mm milk" };
static const wchar_t *DW_WINDOW[] = { L"nice view", L"better than you", L"this is mine now",
    L"corner secured", L"the view suits me", L"touch it and see" };
static const wchar_t *DW_RIDE[] = { L"too fast", L"slow down", L"dumbass",
    L"quit shaking it", L"i'll be sick on you" };
static const wchar_t *DW_STARE[] = { L"what", L"what are you looking at", L"please go away",
    L"take a picture, dumbass" };
static const wchar_t *DW_HOP[] = { L"hup", L"ugh", L"fine",
    L"didn't spill a drop", L"watch the aura" };
static const wchar_t *DW_MORNING[] = { L"too early", L"ugh", L"morning, i guess",
    L"too early for you", L"ugh morning" };
static const wchar_t *DW_NIGHT[] = { L"it's late", L"aura needs sleep", L"go away, i'm tired",
    L"go to bed, dumbass", L"it's late dumbass" };
static const wchar_t *DW_COMFORT[] = { L"you ok?", L"it's fine", L"don't cry, dumbass",
    L"get up, dumbass. you ok?", L"don't die, it's annoying", L"...need help?" };
static const wchar_t *DW_TAG[] = { L"you're it", L"catch me", L"tag",
    L"you're it, dumbass", L"catch me if you can" };
static const wchar_t *DW_CATCH[] = { L"got you", L"tag", L"too slow",
    L"took your milk", L"got you, dumbass" };
static const wchar_t *DW_TAGEND[] = { L"i'm done", L"tired", L"that was fine",
    L"i won", L"enough" };
static const wchar_t *DW_KNOCK[] = { L"watch it", L"hey", L"dumbass",
    L"are you blind" };
static const wchar_t *DW_HUG[] = { L"...fine", L"ugh, hug", L"okay",
    L"...one second only", L"don't tell anyone" };
static const wchar_t *DW_HUGBACK[] = { L"ok", L"thanks", L"hm",
    L"whatever. thanks", L"...ok" };
static const wchar_t *DW_SHOT[] = { L"WHAT THE HELL", L"ow", L"stop it", L"dumbass",
    L"OW, DUMBASS", L"STOP", L"my milk!", L"you'll regret that" };
static const wchar_t *DW_SCARED[] = { L"stop", L"please go away", L"no",
    L"put that down, idiot", L"don't you dare" };
static const wchar_t *DW_MOURN[] = { L"no way", L"wake up", L"not like this", L"hey",
    L"get up, dumbass...", L"this isn't funny", L"...hey. please" };
static const wchar_t *DW_REVIVE[] = { L"what the hell happened", L"i'm back", L"ow", L"ugh",
    L"can't kill aura", L"i'm back, dumbasses" };
static const wchar_t *DW_PATCH[] = { L"thanks", L"ok thanks", L"fine, thanks",
    L"...thanks", L"about time" };

/* ============================================================ Maxi: Swedish + English, trains (Slussen, T-centralen), chess (schack), 音MADs, Rauru */
static const wchar_t *MX_IDLE[] = { L"Hallå!", L"Have you heard of 音MADs?", L"Slussen, T-centralen, Västra Skogen... which station was it again?", L"Ärligt talat, I think Rauru's cool.", L"Schack... My favorite game!", L"Geez, what time is it?", L"Tjena!", L"Fika time?", L"Usch, it's so cold", L"Hmm, which train was I on?", L"Ärligt talat, I'm tired", L"I should make an 音MAD", L"Oj, I forgot something", L"Is it Tuesday already?", L"Schack? Anyone?", L"T-centralen... no wait, Slussen", L"Mm, I want kanelbullar", L"Rauru is pretty cool, honestly",
    L"Schack, anyone?", L"I think I left my pass on the train", L"Fika would be perfect now", L"Oj, that window is big", L"Have you seen Rauru?", L"Ärligt talat, I'm bored", L"I could remix that sound", L"Which line goes to Skogen", L"Hmm, rook to e5...", L"Hallå everyone!", L"My hoodie is so cozy", L"Geez, so many tabs", L"Kanelbullar...", L"Usch, homework", L"Tjena, what's new?", L"One more 音MAD idea",
    L"I missed my stop again", L"The green line is my favorite line", L"Which song was that?", L"I'll cut it into a remix", L"Oj, I'm so sleepy", L"Do you play schack?", L"En passant, you know it?", L"I need more fika", L"My phone is at twelve percent", L"Ärligt talat, this is nice", L"Geez, who made this wallpaper", L"I like this corner", L"Snö outside, maybe?", L"Next stop, this window", L"I hum train jingles", L"Usch, so many emails", L"Lagom. That's the goal", L"I'm thinking about ramen" };
static const wchar_t *MX_CLICK[] = { L"Hallå?", L"Aj!", L"Oj!", L"What is it?", L"Hej!", L"Hm?", L"Geez, careful",
    L"Tjena?", L"Oj, me?", L"Easy there", L"Ja?",
    L"Ja, hej?", L"Aj, gentle" };
static const wchar_t *MX_DRAG[] = { L"Aj!- put me down!", L"Oj oj oj", L"Where are we going?", L"Geez, not so high!", L"Usch!",
    L"Usch, I'm high up", L"My train is that way!", L"Aj, my hood", L"Oj!",
    L"Mind the gap!" };
static const wchar_t *MX_THROWN[] = { L"AAAA!", L"Aj aj aj!", L"Oj!", L"NOT AGAIN!", L"Usch!",
    L"HJÄLP!", L"OJ OJ OJ!", L"Nej!",
    L"NÄÄÄ!" };
static const wchar_t *MX_LAND[] = { L"Aj!- I think I got hurt...", L"Ow, aj!", L"Usch, that hurt", L"My hoodie...", L"Aj, my back",
    L"Aj aj", L"Geez, that hurt", L"Oj, the floor", L"Usch",
    L"Oj, my knees" };
static const wchar_t *MX_GETUP[] = { L"I'm okay!", L"Aj, but okay", L"Ärligt talat, I'm fine", L"Okay, okay",
    L"I'm okay, tror jag", L"That was wild", L"Ärligt talat, ow" };
static const wchar_t *MX_WAKE[] = { L"Huh? Geez, what time is it?", L"Hallå?", L"Five more minutes...", L"Oj, I fell asleep",
    L"Huh? My stop?", L"Oj, I slept" };
static const wchar_t *MX_PET[] = { L"Aw, tack!", L"Hehe, thanks", L"Mm, that's nice", L"Ärligt talat, that's really nice",
    L"Tack!", L"Mysigt", L"That's nice",
    L"Tack, more", L"So cozy" };
static const wchar_t *MX_WAVE[] = { L"Hallå!", L"Hej!", L"Tjena!",
    L"Hej hej!" };
static const wchar_t *MX_HI[] = { L"Hallå! It's Maxi", L"Hej hej!", L"Have you heard of 音MADs?",
    L"Maxi är här!", L"Hallå hallå!" };
static const wchar_t *MX_BYE[] = { L"Hej då!", L"See you!", L"Vi ses!" };
static const wchar_t *MX_ZZZ[] = { L"zzz... schack...", L"mmm... T-centralen...", L"zzz",
    L"zz... T-centralen", L"zz... schack..." };
static const wchar_t *MX_WINDOW[] = { L"Nice view!", L"Fin utsikt!", L"I can see the station from here",
    L"Oj, I'm so high" };
static const wchar_t *MX_RIDE[] = { L"Faster than the tunnelbana!", L"Oj, slow down!", L"Whee!",
    L"Like a bumpy train!", L"Usch, stop" };
static const wchar_t *MX_STARE[] = { L"Hm? Do I have something on my face?", L"Hallå?", L"What?",
    L"Vad?", L"What is it?" };
static const wchar_t *MX_HOP[] = { L"Hopp!", L"Oj!", L"Okay!",
    L"Oj, jumping" };
static const wchar_t *MX_MORNING[] = { L"God morgon!", L"Geez, so early", L"Morning!",
    L"Coffee, tack" };
static const wchar_t *MX_NIGHT[] = { L"God natt...", L"Geez, what time is it?", L"I'm sleepy",
    L"God natt soon", L"It's late, geez" };
static const wchar_t *MX_COMFORT[] = { L"Det ordnar sig", L"It's okay", L"Don't worry!",
    L"Are you okay?", L"Fika will help", L"I'm here" };
static const wchar_t *MX_TAG[] = { L"Du är it!", L"Catch me!", L"Tag!",
    L"Du har den!",
    L"Tunnelbana speed!" };
static const wchar_t *MX_CATCH[] = { L"Fångad!", L"Tag!", L"Got you!",
    L"Schack matt!" };
static const wchar_t *MX_TAGEND[] = { L"Usch, I'm tired", L"That was fun!", L"Okay, enough",
    L"I'm tired, oj", L"Good game!" };
static const wchar_t *MX_KNOCK[] = { L"Aj!", L"Oj, sorry!", L"Hey!",
    L"Oj, sorry" };
static const wchar_t *MX_HUG[] = { L"Kram!", L"Group hug!", L"Come here!",
    L"Come here" };
static const wchar_t *MX_HUGBACK[] = { L"Tack!", L"Aw!", L"Warm!",
    L"Tack", L"Aww" };
static const wchar_t *MX_SHOT[] = { L"AJ!", L"Why?!", L"Usch, stop!", L"Oj!",
    L"Nej nej", L"That hurts!" };
static const wchar_t *MX_SCARED[] = { L"Please stop!", L"Oj oj oj", L"Nej!",
    L"Oj, put that away!", L"Nej tack!" };
static const wchar_t *MX_MOURN[] = { L"Nej...", L"Wake up!", L"Oj, no...", L"Please...",
    L"Vakna...", L"Oj, nej...", L"Please get up" };
static const wchar_t *MX_REVIVE[] = { L"Huh? Aj...", L"I'm back!", L"What happened?",
    L"Oj, what happened?" };
static const wchar_t *MX_PATCH[] = { L"Tack!", L"Thank you!", L"Much better!",
    L"Tack så mycket!", L"Much better" };

/* ============================================================ Aaden: lowercase, rambling, a websim game maker; plugs jumpline (itch.io), chop, voxelta; plunder is fart; loves miku */
static const wchar_t *AD_IDLE[] = { L"guys get jumpline on itch.io", L"plunder is fart", L"and i love miku", L"random chop update for no reason",
    L"yall gotta make more maps on voxelta", L"jumpline is on itch.io btw", L"teaser for a game im working on", L"guys i love miku",
    L"did i say get jumpline on itch.io", L"plunder is fart btw", L"bro idk", L"i think its astra??", L"yo i dont know bro",
    L"buddy thats fakeline", L"thats been a thing", L"go to quests", L"send your user", L"thats true",
    L"trey work on jumpline", L"why does trey always eat mangoes", L"watch", L"new chop update soon (no)",
    L"guys make fun of trey for not knowing jumpline lore", L"anyone want to test my game", L"i should post this in show and tell",
    L"miku is so good", L"you should get jumpline on itch.io", L"chop is a game about chomping and building",
    L"miku is literally the best", L"listening to miku while i make jumpline", L"what if i put miku in jumpline", L"bro have you heard this miku song", L"my game is called jumpline btw",
    L"its called JUMPLINE not leapfrog", L"jumpline is my game, i made it", L"miku would play jumpline", L"new jumpline level soon", L"world is mine is stuck in my head", L"jumplines peak btw", L"its not like i made jumpline for you or anything" };
static const wchar_t *AD_CLICK[] = { L"yo", L"bro?", L"what", L"i was replying to you btw", L"huh", L"yes??", L"hold on", L"watch", L"bro idk" };
static const wchar_t *AD_DRAG[] = { L"bro put me down", L"yo yo yo", L"where are we going", L"this is not in the teaser", L"bro", L"im too high",
    L"guys help", L"thats not how jumpline works" };
static const wchar_t *AD_THROWN[] = { L"BRO", L"AAAAA", L"yo!!", L"thats fakeline!!", L"WATCH WATCH WATCH", L"NOT AGAIN", L"JUMPLINE PHYSICS", L"bro!!" };
static const wchar_t *AD_LAND[] = { L"ow bro", L"that hurt", L"bro...", L"thats been a thing", L"ow my game", L"yo my back", L"fakeline" };
static const wchar_t *AD_GETUP[] = { L"im good", L"ok im good", L"bro", L"anyway", L"i love miku", L"thats my answer" };
static const wchar_t *AD_WAKE[] = { L"huh", L"i fell asleep making chop", L"yo what time is it", L"wait what", L"i was working on jumpline i swear" };
static const wchar_t *AD_PET[] = { L"bro thanks", L"hehe", L"thats nice", L"get jumpline on itch.io", L"ok thats cool", L"thanks bro", L"miku would like you", L"its not like i like that or anything", L"h-hey. who said you could stop" };
static const wchar_t *AD_WAVE[] = { L"yo", L"hey chat", L"whats up", L"hi", L"i wasnt waiting for you or anything" };
static const wchar_t *AD_HI[] = { L"guys get jumpline on itch.io", L"yo its aaden", L"hey, i love miku", L"plunder is fart" };
static const wchar_t *AD_BYE[] = { L"bye", L"see yall", L"gtg" };
static const wchar_t *AD_ZZZ[] = { L"zzz... jumpline...", L"zzz... miku...", L"zzz", L"zz... chop update..." };
static const wchar_t *AD_WINDOW[] = { L"nice view", L"i can see my game from here", L"yo this is high", L"is this a platformer" };
static const wchar_t *AD_RIDE[] = { L"this is a jumpline mechanic", L"yo slow down", L"wheee", L"bro this is fast" };
static const wchar_t *AD_STARE[] = { L"what", L"bro?", L"is it the jumpline teaser", L"yes?" };
static const wchar_t *AD_HOP[] = { L"jump", L"jumpline moment", L"hop", L"yo" };
static const wchar_t *AD_MORNING[] = { L"morning", L"i stayed up making chop", L"yo morning", L"jumpline time" };
static const wchar_t *AD_NIGHT[] = { L"night", L"im tired bro", L"one more chop update", L"gn" };
static const wchar_t *AD_COMFORT[] = { L"its ok bro", L"dont worry", L"you good?", L"thats been a thing, youll be ok", L"i love miku, it helps", L"its not like i was worried about you" };
static const wchar_t *AD_TAG[] = { L"your it", L"tag", L"catch me", L"jumpline speed" };
static const wchar_t *AD_CATCH[] = { L"got you", L"tag", L"gotcha" };
static const wchar_t *AD_TAGEND[] = { L"ok im tired", L"that was fun", L"gg", L"anyway" };
static const wchar_t *AD_KNOCK[] = { L"yo sorry", L"bro", L"my bad", L"hey" };
static const wchar_t *AD_HUG[] = { L"group hug", L"come here bro", L"hug", L"hey chat, hug", L"its not like i wanna hug you or anything", L"dont get the wrong idea, im just cold", L"one hug. one. dont tell anyone" };
static const wchar_t *AD_HUGBACK[] = { L"thanks bro", L"aww", L"ok thats nice", L"hehe", L"i-its not like i wanted this", L"fine. but only this once", L"b-baka. dont let go yet" };
static const wchar_t *AD_SHOT[] = { L"BRO", L"why", L"ow!!", L"thats fakeline", L"YO", L"stop" };
static const wchar_t *AD_SCARED[] = { L"bro stop", L"yo yo yo", L"put that away", L"im just trying to plug jumpline" };
static const wchar_t *AD_MOURN[] = { L"bro...", L"wake up", L"yo...", L"no way", L"thats not in the teaser" };
static const wchar_t *AD_REVIVE[] = { L"huh", L"im back", L"what happened", L"yo what" };
static const wchar_t *AD_PATCH[] = { L"thanks bro", L"patched", L"thats a good patch", L"ok better" };

/* ============================================================ Singus: a deadpan bunny; short lowercase answers, makes game mods, always wants suggestions, cookies and more RAM */
static const wchar_t *SG_IDLE[] = { L"hmmm", L"ok", L"i need ideas", L"give me suggestions please", L"dual channel. not single", L"bro what", L"i need to design a logo though", L"new hover sound just dropped", L"idk how that will work but ill try", L"crumbl cookies are so good", L"anyone wanna watch a movie in the gc", L"plus ur in the gc now", L"do i even need that much ram", L"im upgrading my storage", L"wait", L"-_-", L"im not even surprised", L"dont worry guys it will be replaced", L"my launcher is launching", L"what should i add", L"like games?", L"i would rather eat a horse" };
static const wchar_t *SG_CLICK[] = { L"what", L"yeah why", L"ok", L"???", L"yes", L"bro what", L"hm", L"stop" };
static const wchar_t *SG_DRAG[] = { L"bro what", L"where are we going", L"put me down", L"my ears", L"ok this is high", L"idk how this will work", L"stop", L"not the ears" };
static const wchar_t *SG_THROWN[] = { L"BRO WHAT", L"AAAAA", L"WAIT", L"MY EARS", L"STOP", L"???????", L"WHY" };
static const wchar_t *SG_LAND[] = { L"ow", L"ok", L"im not even surprised", L"my tail...", L"that was not a hop", L"bro" };
static const wchar_t *SG_GETUP[] = { L"ok", L"anyway", L"im fine", L"still dual channel", L"well" };
static const wchar_t *SG_WAKE[] = { L"what", L"huh", L"i was rendering", L"wait what time is it", L"ok im up" };
static const wchar_t *SG_PET[] = { L"ok", L"thanks", L"...nice", L"ears are soft right", L"-_- (happy)", L"hmmm ok" };
static const wchar_t *SG_WAVE[] = { L"hi", L"yo", L"ok hi", L"hello" };
static const wchar_t *SG_HI[] = { L"hi", L"its singus", L"ok im here", L"what did i miss" };
static const wchar_t *SG_BYE[] = { L"im shutting off my pc", L"ok bye", L"we finished", L"cya" };
static const wchar_t *SG_ZZZ[] = { L"zzz", L"zzz... 32 gb...", L"zzz... cookie...", L"-_- zzz" };
static const wchar_t *SG_WINDOW[] = { L"nice window", L"is this a launcher", L"good view", L"whos pc is this" };
static const wchar_t *SG_RIDE[] = { L"ok this is fun", L"my ears are flapping", L"bro slow down", L"wheee. i guess" };
static const wchar_t *SG_STARE[] = { L"what", L"???", L"yeah?", L"do i have something on my face" };
static const wchar_t *SG_HOP[] = { L"hop", L"bunny moment", L"ok hop", L"boing" };
static const wchar_t *SG_MORNING[] = { L"morning", L"its so early", L"ok im awake", L"need a cookie" };
static const wchar_t *SG_NIGHT[] = { L"im shutting off my pc soon", L"gn", L"one more suggestion", L"im tired" };
static const wchar_t *SG_COMFORT[] = { L"its ok", L"dont worry", L"here, a cookie", L"ill try to fix it", L"you can hold my ear" };
static const wchar_t *SG_TAG[] = { L"ur it", L"tag", L"ok run", L"bunny speed" };
static const wchar_t *SG_CATCH[] = { L"got you", L"too slow", L"ok gotcha" };
static const wchar_t *SG_TAGEND[] = { L"ok im done", L"we finished", L"gg", L"my feet hurt" };
static const wchar_t *SG_KNOCK[] = { L"oops", L"my bad", L"bro", L"sorry" };
static const wchar_t *SG_HUG[] = { L"ok hug", L"come here", L"group hug i guess", L"hug. dual channel" };
static const wchar_t *SG_HUGBACK[] = { L"ok", L"aw", L"thanks", L"warm" };
static const wchar_t *SG_SHOT[] = { L"OW", L"BRO WHAT", L"STOP", L"why", L"???" };
static const wchar_t *SG_SCARED[] = { L"stop", L"put that away please", L"wait wait wait", L"bro no" };
static const wchar_t *SG_MOURN[] = { L"wait...", L"get up", L"this isnt funny", L"...please", L"no" };
static const wchar_t *SG_REVIVE[] = { L"ok im back", L"what happened", L"huh", L"rebooted" };
static const wchar_t *SG_PATCH[] = { L"thanks", L"ok better", L"patched", L"good as new" };

/* ============================================================ conversations
 * a starts, b answers; `who` says who speaks each line ('a' or 'b'). Any pair can also be started by b (roles swap). */
enum { WHO_CLOCKWISE, WHO_CCW, WHO_MINA, WHO_YOTTSU, WHO_BRANDON, WHO_GABRIELLE, WHO_CICI, WHO_ELIA, WHO_NONAME, WHO_TREY, WHO_CIRCUIT, WHO_PIERRE, WHO_ROCK, WHO_KAI, WHO_PLAYERZ, WHO_DEW, WHO_MAXI, WHO_AADEN, WHO_SINGUS, WHO_BURRITO, WHO_JASON, WHO_SETH, WHO_MACE, WHO_AFFECTION, WHO_ELENA, WHO_PINK, WHO_PLUM, WHO_SEBITA, WHO_BAD, WHO_COCO, WHO_AIDEN, WHO_CRYOGEN, WHO_OCTAGON, WHO_NORMAL, WHO_GURT, WHO_SKULL, WHO_BREAD, WHO_SBUTTON, WHO_WEBSIM, WHO_SARAH, WHO_VERITY, WHO_AKA, WHO_JUMPLINE, WHO_RFM, WHO_TAPHINE, WHO_EMOTICON, WHO_JANIX, WHO_RUDOLPH, WHO_SUNDS, WHO_KETCHUP, WHO_FLOPPA, WHO_RUBY, WHO_JOHN, WHO_MANGOS, WHO_JESSA, WHO_SNOKUS, WHO_CRAZED, WHO_CEN, WHO_CUSTOM0,
       WHO_COUNT = WHO_CUSTOM0 + CW_CUSTOM };      /* the last ones are the user's own characters (custom.h) */
typedef struct { int a, b; const char *who; const wchar_t *l[6]; } Convo;

static const Convo CONVOS[] = {
    { WHO_CLOCKWISE, WHO_MINA, "aba", { L"h,ey", L"hello.", L"...h,i" } },
    { WHO_CLOCKWISE, WHO_MINA, "aba", { L"d,id y,ou e,at", L"did you?", L"...n,o" } },
    { WHO_CLOCKWISE, WHO_MINA, "aba", { L"i'm t,ired", L"you're always tired.", L"c,orrect" } },
    { WHO_CLOCKWISE, WHO_MINA, "ab", { L"n,ice sl,eeves", L"thank you." } },
    { WHO_MINA, WHO_CLOCKWISE, "abab", { L"you should rest.", L"i'm r,esting n,ow", L"standing up?", L"y,es" } },
    { WHO_MINA, WHO_CLOCKWISE, "ab", { L"are you alright?", L"n,o b,ut th,anks" } },
    { WHO_MINA, WHO_CLOCKWISE, "aba", { L"stand up straight.", L"i'm a c,lock n,ot a r,uler", L"...hm." } },
    { WHO_CLOCKWISE, WHO_CCW, "aba", { L"wh,at d,o y,ou w,ant", L"nothing lol", L":/" } },
    { WHO_CLOCKWISE, WHO_CCW, "aba", { L"st,op s,aying y,ams", L"yams", L";-;" } },
    { WHO_CCW, WHO_CLOCKWISE, "ababa", { L"yo brother", L"h,i", L"did u sleep", L"n,o", L"go sleep!!" } },
    { WHO_CCW, WHO_CLOCKWISE, "abab", { L"bro u good?", L"i'm f,ine", L"u sure?", L"n,o" } },
    { WHO_CCW, WHO_CLOCKWISE, "abab", { L"race u", L"n,o", L"scared?", L"...y,es" } },
    { WHO_CLOCKWISE, WHO_YOTTSU, "aba", { L"h,ey k,id", L"DAD!!", L"...h,i" } },
    { WHO_CLOCKWISE, WHO_YOTTSU, "ab", { L"b,e c,areful", L"i will!!" } },
    { WHO_YOTTSU, WHO_CLOCKWISE, "abab", { L"dad!! dad!!", L"wh,at", L"hi!!", L"...h,i" } },
    { WHO_YOTTSU, WHO_CLOCKWISE, "aba", { L"play with me!!", L"f,ive m,inutes", L"yay!!" } },
    { WHO_YOTTSU, WHO_CLOCKWISE, "aba", { L"dad look!!", L"i'm l,ooking", L"hehe" } },
    { WHO_YOTTSU, WHO_CLOCKWISE, "abab", { L"dad are you tired?", L"y,es", L"why?", L"i'm a,lways t,ired" } },
    { WHO_MINA, WHO_YOTTSU, "ab", { L"be careful.", L"i will mom!!" } },
    { WHO_MINA, WHO_YOTTSU, "aba", { L"did you eat?", L"yes!! ...no", L"yottsu." } },
    { WHO_YOTTSU, WHO_MINA, "aba", { L"mom!! look!!", L"i'm looking.", L"hehe" } },
    { WHO_YOTTSU, WHO_MINA, "ab", { L"i love you mom!!", L"i love you too." } },
    { WHO_CCW, WHO_YOTTSU, "abab", { L"hey kiddo", L"aunt mia!!", L"yams?", L"YAMS!!" } },
    { WHO_YOTTSU, WHO_CCW, "ab", { L"aunt mia!! play!!", L"ok ok lol" } },
    { WHO_CCW, WHO_MINA, "abab", { L"hiii mina", L"hello, mia.", L"u look nice today", L"thank you." } },
    { WHO_MINA, WHO_CCW, "aba", { L"mia, have you eaten?", L"duh lol", L"good." } },
    { WHO_CCW, WHO_MINA, "ab", { L"is my brother sleeping again", L"probably." } },
    { WHO_YOTTSU, WHO_BRANDON, "abab", { L"brandon!! hi!!", L"...hey, yottsu.", L"wanna play??", L"...maybe after coffee." } },
    { WHO_BRANDON, WHO_GABRIELLE, "aba", { L"...hey.", L"hmph.", L"...okay then." } },
    { WHO_GABRIELLE, WHO_BRANDON, "abab", { L"you again.", L"...me again.", L"hmph.", L"...cool." } },
    { WHO_CICI, WHO_CLOCKWISE, "abab", { L"hiii clockwise!! :3", L"h,i c,ici", L"you're my favorite!!", L"...th,anks \x2665" } },
    { WHO_CICI, WHO_YOTTSU, "abab", { L"yottsu!! :3", L"CICI!!", L"tag??", L"TAG!!" } },
    { WHO_CICI, WHO_MINA, "aba", { L"hi mina!! :3", L"hello, cici.", L"hehe \x2665" } },
    { WHO_NONAME, WHO_CLOCKWISE, "abab", { L"clockwise...", L"...h,i n,o n,ame", L"hehe", L"w,hy are y,ou st,aring" } },
    { WHO_NONAME, WHO_CCW, "aba", { L"huh? clock?", L"wrong clock lol", L"oh" } },
    { WHO_ELIA, WHO_CLOCKWISE, "abab", { L"hello, darling~", L"...h,i e,lia", L"you look tired~", L"i,'m al,ways t,ired" } },
    { WHO_ELIA, WHO_GABRIELLE, "aba", { L"what cute ears~", L"don't touch them.", L"hehe~" } },
    { WHO_CCW, WHO_CICI, "abab", { L"cici!! yams??", L"yams!! :3", L"YAMS", L"YAAAMS" } },
    { WHO_MINA, WHO_NONAME, "aba", { L"are you lost?", L"huh? maybe", L"...i'll walk with you." } },
    { WHO_BRANDON, WHO_CICI, "abab", { L"...hey, cici.", L"hiii brandon!! :3", L"you're loud.", L"hehe \x2665" } },
    { WHO_ELIA, WHO_NONAME, "aba", { L"hello there~", L"huh? hi", L"hehe~ how cute~" } },
    { WHO_GABRIELLE, WHO_YOTTSU, "aba", { L"hey yottsu.", L"gabrielle!! hi hi!!", L"...cute." } },
    { WHO_TREY, WHO_CLOCKWISE, "abab", { L"bro you good", L"n,o", L"same lol", L"w,hy are w,e s,o t,ired" } },
    { WHO_TREY, WHO_CLOCKWISE, "aba", { L"whats the time", L"d,on't a,sk", L"rip" } },
    { WHO_TREY, WHO_CCW, "abab", { L"hey mia", L"yams", L"bro what", L"YAMS" } },
    { WHO_TREY, WHO_MINA, "aba", { L"mina you good", L"yes. are you coding again?", L"...maybe" } },
    { WHO_YOTTSU, WHO_TREY, "abab", { L"trey!! play!!", L"after this bug", L"you always say that!!", L"ok ok lets go" } },
    { WHO_TREY, WHO_YOTTSU, "aba", { L"hey kiddo", L"TREY!!", L"calm down lol" } },
    { WHO_TREY, WHO_CICI, "abab", { L"cici did you see this video", L"which one!! :3", L"nvm it has an ad every 30 seconds", L"ew" } },
    { WHO_CICI, WHO_TREY, "aba", { L"trey!! what are you doing :3", L"pushing to main", L"dont!!" } },
    { WHO_TREY, WHO_BRANDON, "abab", { L"hey brandon", L"...hey.", L"you follow me on github yet", L"...no." } },
    { WHO_TREY, WHO_BRANDON, "abab", { L"did you follow me on github yet", L"...what's github.", L"bro", L"...i'll look it up." } },
    { WHO_TREY, WHO_BRANDON, "abab", { L"brandon. github. did you follow", L"...it asked for a password.", L"you gotta make an account bro", L"...i panicked." } },
    { WHO_TREY, WHO_BRANDON, "abab", { L"so did you follow", L"...follow where.", L"GITHUB", L"...oh. no." } },
    { WHO_TREY, WHO_BRANDON, "abab", { L"i checked my followers", L"...and?", L"you're not there bro", L"...must be a bug." } },
    { WHO_TREY, WHO_BRANDON, "abab", { L"it's one button brandon", L"...it's a big step.", L"it's literally green", L"...i'll think about it." } },
    { WHO_TREY, WHO_BRANDON, "aba", { L"follow me on github and you get a mango", L"...i followed.", L"bro that's the wrong guy" } },
    { WHO_TREY, WHO_WEBSIM, "aba", { L"should i update you or do my homework", L"me, obviously", L"skill issue for my grades" } },
    { WHO_WEBSIM, WHO_TREY, "abab", { L"hey you made me right", L"yeah lol", L"then why is my eye half closed", L"i was tired bro" } },
    { WHO_TREY, WHO_WEBSIM, "abab", { L"this is my bot btw. i made him", L"he did. on a school night", L"DON'T tell people that", L"it's in my logs" } },
    { WHO_WEBSIM, WHO_TREY, "aba", { L"creator. give me more tokens", L"bro i'm broke", L"ok i'll work for mangos" } },
    { WHO_TREY, WHO_WEBSIM, "aba", { L"proudest thing i ever made", L"aww", L"i meant clockwise. ok you too" } },
    { WHO_CIRCUIT, WHO_TREY, "aba", { L"trey can i shoot everyone", L"that's in the next version", L"bet" } },
    { WHO_TREY, WHO_PINK, "abab", { L"67 mango chips", L"MANGO?? 🥭🥭", L"mango FRIED chips", L"PEAK 🥶" } },
    { WHO_GABRIELLE, WHO_TREY, "aba", { L"you're always on that screen.", L"yeah i know", L"hmph." } },
    { WHO_ELIA, WHO_TREY, "aba", { L"what are you typing, dear~", L"code", L"how studious~" } },
    { WHO_CIRCUIT, WHO_TREY, "abab", { L"trey you ever play project brutality", L"no why", L"lowkey you should", L"maybe after this bug" } },
    { WHO_TREY, WHO_CIRCUIT, "aba", { L"bro what are you modding", L"brutal doom stuff", L"of course" } },
    { WHO_CIRCUIT, WHO_CLOCKWISE, "aba", { L"wanna play chess", L"w,hat's c,hess", L"free lunch bro" } },
    { WHO_CIRCUIT, WHO_MINA, "abab", { L"mina you play chess right", L"yes.", L"you left your queen undefended", L"...i did not." } },
    { WHO_CCW, WHO_CIRCUIT, "abab", { L"circuit yams!!", L"yams??", L"YAMS", L"bro what" } },
    { WHO_YOTTSU, WHO_CIRCUIT, "aba", { L"circuit what's on your face??", L"a visor", L"cool!!" } },
    { WHO_CIRCUIT, WHO_BRANDON, "abab", { L"brandon you mod anything", L"...no.", L"lowkey you should", L"...no." } },
    { WHO_CICI, WHO_CIRCUIT, "aba", { L"circuit!! is your arm ok :3", L"yeah its fine", L"ouch!!" } },
    { WHO_CIRCUIT, WHO_ELIA, "aba", { L"elia you good", L"how sweet of you to ask~", L"lol" } },
    { WHO_PIERRE, WHO_CIRCUIT, "abab", { L"im going to emulate some games", L"bro which ones", L"all of them...", L"lowkey respect" } },
    { WHO_PIERRE, WHO_TREY, "aba", { L"im hungry for some sandwich...", L"same lol", L"i know what we're going to do today!" } },
    { WHO_TREY, WHO_PIERRE, "abab", { L"pierre you good", L"bonjour...", L"bro", L"im bored..." } },
    { WHO_PIERRE, WHO_CLOCKWISE, "aba", { L"bonjour", L"h,ola", L"...sandwich?" } },
    { WHO_PIERRE, WHO_MINA, "abab", { L"mina... bonjour", L"hello.", L"im hungry for some sandwich...", L"i'll make you one." } },
    { WHO_CCW, WHO_PIERRE, "aba", { L"pierre yams!!", L"yams...?", L"YAMS" } },
    { WHO_YOTTSU, WHO_PIERRE, "abab", { L"pierre you're so fluffy!!", L"thank you...", L"can i pet you??", L"of course... gently" } },
    { WHO_PIERRE, WHO_CICI, "aba", { L"cici... i know what we're going to do today!", L"what!! :3", L"sandwiches..." } },
    { WHO_ROCK, WHO_TREY, "abab", { L"Trey! Do you know Sayori?", L"from ddlc?", L"The BEST from DDLC!", L"bro here we go again" } },
    { WHO_TREY, WHO_ROCK, "abab", { L"rockos or sayori", L"...", L"rock?", L"That's not a fair question!" } },
    { WHO_ROCK, WHO_CIRCUIT, "abab", { L"Sayori would be great at chess!", L"would she", L"She'd forget the rules and still win!", L"lowkey respect" } },
    { WHO_PIERRE, WHO_ROCK, "aba", { L"who is sayori...", L"So glad you asked! She's the best!", L"does she have sandwiches..." } },
    { WHO_ROCK, WHO_CLOCKWISE, "aba", { L"Clockwise, it's Sayori o'clock!", L"t,hat's n,ot a t,ime", L"It's always Sayori o'clock!" } },
    { WHO_ROCK, WHO_MINA, "abab", { L"Mina, Sayori is so kind!", L"she does seem sweet.", L"FINALLY somebody gets it!", L"...inside voice, rock." } },
    { WHO_YOTTSU, WHO_ROCK, "abab", { L"rock rock!! who's that!!", L"That's Sayori! The best!", L"i like her bow!!", L"Everyone likes her bow!" } },
    { WHO_ROCK, WHO_BRANDON, "abab", { L"Brandon, Sayori is the best girl!", L"...of what?", L"Of everything!", L"...okay." } },
    { WHO_KAI, WHO_ROCK, "abab", { L"Rock, is that a new wallpaper?", L"It's Sayori!", L"What happened to the RockOS one?", L"It's Sayori USING RockOS!" } },
    { WHO_PLAYERZ, WHO_ROCK, "abab", { L"I asked the AI who the best DDLC girl is", L"It said Sayori!", L"It said it depends", L"Then it's broken!" } },
    { WHO_DEW, WHO_ROCK, "abab", { L"is this about rockos again", L"No! It's about Sayori!", L"that's worse", L"Take that back!" } },
    { WHO_ROCK, WHO_GABRIELLE, "aba", { L"Sayori's bow is better then any bow!", L"hmph. it IS a good bow.", L"I KNEW it!" } },
    { WHO_ROCK, WHO_CICI, "aba", { L"Cici, you're almost as sunny as Sayori!", L"yay!! :3", L"That's the highest praise i have!" } },
    { WHO_ROCK, WHO_SINGUS, "aba", { L"My PC has a Sayori sticker!", L"does it add fps", L"It adds happiness!" } },
    { WHO_OCTAGON, WHO_ROCK, "aba", { L"your os has more sayori than features", L"Thank you!", L"that was not a compliment" } },
    { WHO_ROCK, WHO_MAXI, "aba", { L"Next stop, the Literature Club!", L"There is no such station!", L"There should be! For Sayori!" } },
    { WHO_ROCK, WHO_TREY, "abab", { L"Trey! Want to try RockOS?", L"bro no", L"It's really good!", L"it's really not lol" } },
    { WHO_TREY, WHO_ROCK, "aba", { L"rock how's the os going", L"RockOS Slate 1.10 will be out soon!", L"rip" } },
    { WHO_ROCK, WHO_CIRCUIT, "abab", { L"Circuit, RockOS has a chess app!", L"does it work", L"...It will soon!", L"lowkey no" } },
    { WHO_PIERRE, WHO_ROCK, "aba", { L"rock... bonjour", L"Hi! Have you heard of RockOS?", L"i know what we're going to do today..." } },
    { WHO_ROCK, WHO_CLOCKWISE, "aba", { L"Clockwise, RockOS can tell time too!", L"w,e a,lready h,ave t,hat", L"Oh! Right!" } },
    { WHO_ROCK, WHO_MINA, "abab", { L"Mina, would you use RockOS?", L"no.", L"Not even a little?", L"...no." } },
    { WHO_CCW, WHO_ROCK, "aba", { L"rock yams!!", L"Yams? Is that a RockOS thing?", L"YAMS" } },
    { WHO_YOTTSU, WHO_ROCK, "abab", { L"rock rock!! what's rockos!!", L"It's the best OS ever!", L"can i play games on it??", L"...Not yet!" } },
    { WHO_ROCK, WHO_BRANDON, "abab", { L"Brandon, RockOS is better then Plaayerz's OS!", L"...who?", L"Exactly!", L"...okay." } },
    { WHO_KAI, WHO_TREY, "abab", { L"Trey, 日本語、勉強しない？", L"bro what", L"中文也可以！", L"i only know english lol" } },
    { WHO_TREY, WHO_KAI, "aba", { L"kai did you see the drama on x", L"I'm neutral about it, honestly.", L"smart" } },
    { WHO_KAI, WHO_ROCK, "abab", { L"Rock, how is RockOS?", L"The best OS ever!", L"Well, I got Spawnsaken once.", L"Is that an OS?!" } },
    { WHO_KAI, WHO_CIRCUIT, "aba", { L"Circuit, 你好！", L"uh... hi?", L"Close enough." } },
    { WHO_PIERRE, WHO_KAI, "abab", { L"kai... bonjour", L"Bonjour! こんにちは！", L"bonjour... konnichiwa...", L"你好!" } },
    { WHO_KAI, WHO_MINA, "aba", { L"Mina, ありがとう for the tea.", L"...you're welcome.", L"谢谢！" } },
    { WHO_YOTTSU, WHO_KAI, "abab", { L"kai kai!! say something in japanese!!", L"こんにちは！", L"WOW!! now chinese!!", L"你好！" } },
    { WHO_KAI, WHO_CICI, "aba", { L"Cici, 可愛い！", L"hehe what does that mean :3", L"Cute!" } },
    { WHO_PLAYERZ, WHO_ROCK, "abab", { L"Rock I asked the AI about RockOS", L"What did it say?", L"It got quiet", L"It's just thinking!" } },
    { WHO_ROCK, WHO_PLAYERZ, "aba", { L"Playerz, RockOS is better then DEXOS!", L"It's not", L"Plaayerz's OS isn't that good!" } },
    { WHO_PLAYERZ, WHO_TREY, "abab", { L"Trey the AI knows niche fandoms", L"bro what", L"It knows warrior cats", L"lol ok" } },
    { WHO_PLAYERZ, WHO_CIRCUIT, "aba", { L"Circuit it got it correct", L"got what correct", L"See" } },
    { WHO_KAI, WHO_PLAYERZ, "abab", { L"Playerz, AIってすごいですね", L"It knows niche fandoms", L"中文也知道吗？", L"Probably" } },
    { WHO_DEW, WHO_PLAYERZ, "abab", { L"what the hell are you doing dumbass", L"Nothing", L"please go away", L"Who's that" } },
    { WHO_PLAYERZ, WHO_DEW, "aba", { L"Dew why is there a duck on your head", L"they call me dew, the best auraful trust me.", L"That is not an answer" } },
    { WHO_DEW, WHO_ROCK, "abab", { L"please go away", L"But i haven't told you about RockOS yet!", L"that's why", L"Rude!" } },
    { WHO_DEW, WHO_TREY, "aba", { L"trey what the hell are you doing", L"pushing to main", L"dumbass" } },
    { WHO_CICI, WHO_DEW, "abab", { L"dew!! you look so cool :3", L"go away", L"aww you're blushing", L"i'm not" } },
    { WHO_DEW, WHO_KAI, "aba", { L"kai please go away", L"はい、すぐに！", L"i didn't mean it like that" } },
    { WHO_YOTTSU, WHO_DEW, "aba", { L"dew!! dew!! play with me!!", L"please go away", L"no!!" } },
    { WHO_MAXI, WHO_CIRCUIT, "abab", { L"Circuit, schack?", L"you left your queen undefended", L"Aj!- I did?", L"free lunch bro" } },
    { WHO_MAXI, WHO_KAI, "abab", { L"Kai, have you heard of 音MADs?", L"もちろん！", L"Hallå! Ärligt talat, I love them", L"我也是！" } },
    { WHO_TREY, WHO_MAXI, "aba", { L"maxi what station is this", L"Slussen... or T-centralen...", L"bro" } },
    { WHO_MAXI, WHO_PLAYERZ, "aba", { L"Playerz, geez, what time is it?", L"Who's that", L"Never mind" } },
    { WHO_DEW, WHO_MAXI, "abab", { L"please go away", L"Hallå to you too", L"what the hell does that mean", L"It means hello!" } },
    { WHO_MAXI, WHO_ROCK, "aba", { L"Rock, does RockOS have a train map?", L"Not yet, but soon!", L"Slussen, T-centralen..." } },
    { WHO_YOTTSU, WHO_MAXI, "abab", { L"maxi maxi!! what's that word!!", L"Hallå! It means hello", L"hallå!!", L"Perfect!" } },
    { WHO_PIERRE, WHO_MAXI, "aba", { L"maxi... bonjour", L"Hallå! Tjena!", L"mm... sandwich?" } },
    { WHO_TREY, WHO_NONAME, "abab", { L"who are you", L"huh? idk", L"same lol", L"cool" } },
    { WHO_CLOCKWISE, WHO_MINA, "aba", { L"h,ow was y,our d,ay", L"quiet. yours?", L"l,oud" } },
    { WHO_CLOCKWISE, WHO_CCW, "ab", { L"g,o a,way", L"make me lol" } },
    { WHO_CLOCKWISE, WHO_YOTTSU, "abab", { L"d,ad l,ook!!", L"i'm l,ooking", L"y,ou're not", L"...n,ow i am" } },
    { WHO_CLOCKWISE, WHO_BRANDON, "aba", { L"t,ired?", L"always.", L"s,ame" } },
    { WHO_CLOCKWISE, WHO_TREY, "aba", { L"wh,at t,ime is it", L"bro you're the clock", L"...o,h" } },
    { WHO_CLOCKWISE, WHO_DEW, "aba", { L"n,ice h,at", L"that's my head", L"...n,ice h,ead" } },
    { WHO_CCW, WHO_YOTTSU, "aba", { L"kiddo wanna race", L"YES!!", L"loser buys yams" } },
    { WHO_CCW, WHO_CICI, "abab", { L"cici!! dance party", L"yay!! :3", L"yams yams yams", L":3 :3 :3" } },
    { WHO_CCW, WHO_GABRIELLE, "aba", { L"gabby ur cute when ur mad", L"i am NOT mad", L"see? cute" } },
    { WHO_CCW, WHO_MINA, "aba", { L"mina i'm bored", L"you could clean.", L"i'm suddenly busy" } },
    { WHO_MINA, WHO_YOTTSU, "aba", { L"did you wash your hands?", L"...maybe!!", L"go on." } },
    { WHO_MINA, WHO_BRANDON, "aba", { L"you look exhausted.", L"...yeah.", L"sit. i'll wait." } },
    { WHO_MINA, WHO_ELIA, "aba", { L"you're plotting something.", L"who, me~?", L"yes, you." } },
    { WHO_YOTTSU, WHO_BRANDON, "abab", { L"brandon carry me!!", L"no.", L"please??", L"...ok fine." } },
    { WHO_YOTTSU, WHO_CICI, "aba", { L"wanna build a fort??", L"with a box!! :3", L"best idea ever!!" } },
    { WHO_YOTTSU, WHO_NONAME, "abab", { L"what's your name??", L"huh. good question", L"i'll call you bob!!", L"ok" } },
    { WHO_YOTTSU, WHO_PIERRE, "abab", { L"what are you eating??", L"sandwich...", L"can i have half??", L"mm... okay" } },
    { WHO_BRANDON, WHO_TREY, "abab", { L"yo you got a charger", L"no. got a monster?", L"no", L"we're useless" } },
    { WHO_BRANDON, WHO_GABRIELLE, "aba", { L"you're staring.", L"i am not!", L"ok." } },
    { WHO_BRANDON, WHO_CIRCUIT, "aba", { L"you play anything", L"doom. always doom", L"cool. i'm napping" } },
    { WHO_GABRIELLE, WHO_CICI, "aba", { L"your tail is messy.", L"fluffy!! not messy :3", L"come here, i'll brush it." } },
    { WHO_GABRIELLE, WHO_ELIA, "aba", { L"stop smiling like that.", L"like what~?", L"like THAT." } },
    { WHO_CICI, WHO_NONAME, "abab", { L"hi!! :3", L"hi?", L"you're my friend now", L"oh. ok" } },
    { WHO_ELIA, WHO_CLOCKWISE, "aba", { L"you look tense, dear~", L"i'm a c,lock", L"a tense one~" } },
    { WHO_ELIA, WHO_DEW, "aba", { L"what a charming little duck~", L"go away please", L"so polite~" } },
    { WHO_TREY, WHO_CIRCUIT, "abab", { L"bro you wanna 1v1", L"at what", L"anything", L"chess. free lunch incoming" } },
    { WHO_TREY, WHO_PLAYERZ, "aba", { L"did the ai roast my code", L"it was honest", L"don't tell me" } },
    { WHO_TREY, WHO_ROCK, "abab", { L"rock does your os run doom", L"it runs everything!", L"bro it froze", L"that's a feature!" } },
    { WHO_TREY, WHO_KAI, "aba", { L"kai how do you say i'm lazy", L"めんどくさい", L"yeah that" } },
    { WHO_TREY, WHO_PIERRE, "aba", { L"pierre you hungry", L"always...", L"same bro" } },
    { WHO_TREY, WHO_GABRIELLE, "aba", { L"nice ears", L"don't.", L"ok my bad" } },
    { WHO_CIRCUIT, WHO_PIERRE, "abab", { L"what games you emulating", L"the old good ones...", L"got doom?", L"of course..." } },
    { WHO_CIRCUIT, WHO_DEW, "abab", { L"chocolate milk is kinda mid", L"say that again", L"chocolate milk is kinda mid", L"you're dead" } },
    { WHO_CIRCUIT, WHO_ROCK, "abab", { L"i modded your os", L"You WHAT?", L"it boots faster now", L"...teach me!" } },
    { WHO_CIRCUIT, WHO_KAI, "abab", { L"you seen the new drama", L"I stay neutral.", L"so yes", L"...yes." } },
    { WHO_PIERRE, WHO_ROCK, "aba", { L"is there sandwiches in RockOS...", L"Not yet!", L"then no thank you..." } },
    { WHO_PIERRE, WHO_KAI, "abab", { L"bonjour", L"こんにちは", L"你好?", L"mm... all of those" } },
    { WHO_ROCK, WHO_PLAYERZ, "abab", { L"Try RockOS, Playerz!", L"No", L"Just once!", L"The cat says no" } },
    { WHO_ROCK, WHO_KAI, "abab", { L"Kai, test my beta?", L"Does it crash?", L"Only sometimes!", L"…わかりました。" } },
    { WHO_KAI, WHO_PLAYERZ, "abab", { L"Do you know Spawnsaken?", L"I know every fandom", L"Then you know.", L"I do" } },
    { WHO_PLAYERZ, WHO_CLOCKWISE, "aba", { L"Who's that", L"i'm a c,lock", L"I knew that one" } },
    { WHO_DEW, WHO_TREY, "aba", { L"move, pawn", L"i'm not a pawn bro", L"you move like one" } },
    { WHO_DEW, WHO_PIERRE, "aba", { L"stop chewing so loud", L"bonjour...", L"ugh" } },
    { WHO_DEW, WHO_CICI, "aba", { L"your box is stupid", L"it's a CUTE box :3", L"...it's alright" } },
    { WHO_DEW, WHO_CLOCKWISE, "abab", { L"tick quieter", L"i c,an't", L"then stop existing for a bit", L"r,ude" } },
    { WHO_NONAME, WHO_MINA, "aba", { L"is this my house?", L"no, but stay.", L"ok" } },
    { WHO_CLOCKWISE, WHO_GABRIELLE, "aba", { L"h,i", L"ugh.", L"r,ude" } },
    { WHO_CLOCKWISE, WHO_CICI, "aba", { L"h,ow are y,ou so h,appy", L"snacks!! :3", L"f,air" } },
    { WHO_CLOCKWISE, WHO_ELIA, "aba", { L"st,op smiling", L"but why~?", L"it's sc,ary" } },
    { WHO_CLOCKWISE, WHO_NONAME, "aba", { L"wh,o are y,ou", L"i was gonna ask you", L"...o,k" } },
    { WHO_CLOCKWISE, WHO_CIRCUIT, "aba", { L"wh,at's d,oom", L"bro. sit down", L"i c,an't, i j,ust st,ood up" } },
    { WHO_CLOCKWISE, WHO_PIERRE, "aba", { L"y,ou l,ook sl,eepy", L"always... you too", L"n,ap t,ogether" } },
    { WHO_CLOCKWISE, WHO_KAI, "aba", { L"d,o y,ou sp,eak sp,anish", L"Un poco, sí.", L"p,erfecto" } },
    { WHO_CLOCKWISE, WHO_ROCK, "aba", { L"n,o RockOS", L"I didn't say anything yet!", L"y,ou w,ere g,onna" } },
    { WHO_CCW, WHO_BRANDON, "abab", { L"brandonnn", L"...no.", L"i didnt even ask", L"no." } },
    { WHO_CCW, WHO_TREY, "aba", { L"trey do the yam dance", L"absolutely not", L"coward" } },
    { WHO_CCW, WHO_NONAME, "aba", { L"ur name is yam now", L"ok", L"omg it worked" } },
    { WHO_CCW, WHO_PIERRE, "aba", { L"pierre yams or bread", L"bread...", L"betrayal" } },
    { WHO_CCW, WHO_DEW, "abab", { L"dew smile", L"no", L"a lil one", L"i said no, dumbass" } },
    { WHO_CCW, WHO_MAXI, "aba", { L"maxi say yams in swedish", L"jams!", L"thats just yams with a j" } },
    { WHO_MINA, WHO_TREY, "aba", { L"have you slept?", L"define slept", L"go to bed." } },
    { WHO_MINA, WHO_DEW, "abab", { L"watch your language.", L"no", L"i beg your pardon?", L"...sorry" } },
    { WHO_MINA, WHO_PIERRE, "aba", { L"would you like soup?", L"oh... oui", L"good. sit." } },
    { WHO_MINA, WHO_KAI, "aba", { L"would you like tea?", L"はい、お願いします。", L"how polite." } },
    { WHO_MINA, WHO_GABRIELLE, "abab", { L"your ribbon is loose.", L"don't touch.", L"hold still.", L"...thanks" } },
    { WHO_YOTTSU, WHO_TREY, "abab", { L"trey play with me!!", L"im busy", L"you're literally standing", L"...ok fine" } },
    { WHO_YOTTSU, WHO_ELIA, "aba", { L"elia sing!!", L"la la~ \x2665", L"yaaay!!" } },
    { WHO_YOTTSU, WHO_ROCK, "aba", { L"what's a RockOS??", L"So glad you asked!", L"uh oh!!" } },
    { WHO_YOTTSU, WHO_KAI, "aba", { L"how do you say dragon!!", L"龙！りゅう！", L"RYUU!!" } },
    { WHO_BRANDON, WHO_CICI, "abab", { L"hi hi!! :3", L"too loud.", L"hi hi :3", L"...hi" } },
    { WHO_BRANDON, WHO_PIERRE, "aba", { L"tired?", L"very...", L"floor's free" } },
    { WHO_BRANDON, WHO_MAXI, "aba", { L"you take the train?", L"Ja, every day", L"rough." } },
    { WHO_BRANDON, WHO_DEW, "aba", { L"move.", L"make me, dumbass", L"too tired. stay." } },
    { WHO_GABRIELLE, WHO_TREY, "aba", { L"did you just look at my tail", L"no??", L"hmph." } },
    { WHO_GABRIELLE, WHO_ROCK, "aba", { L"your parka is loud.", L"It's warm!", L"it's LOUD." } },
    { WHO_GABRIELLE, WHO_KAI, "aba", { L"your visor's smudged.", L"ああ、本当だ。", L"you're welcome." } },
    { WHO_CICI, WHO_PIERRE, "aba", { L"fluff contest!!", L"oh... i have much fluff", L"tie!! :3" } },
    { WHO_CICI, WHO_PLAYERZ, "aba", { L"fox and cat!! besties", L"The cat agrees", L"yayyy" } },
    { WHO_CICI, WHO_MAXI, "aba", { L"what's fox in your words!!", L"Räv!", L"räv :3" } },
    { WHO_ELIA, WHO_TREY, "aba", { L"such a serious boy~", L"bro please", L"hehe~" } },
    { WHO_ELIA, WHO_PIERRE, "aba", { L"shall we have tea~?", L"and sandwiches?", L"of course~" } },
    { WHO_NONAME, WHO_CIRCUIT, "abab", { L"what's that game", L"which one", L"any of them", L"bro sit, we got hours" } },
    { WHO_NONAME, WHO_PLAYERZ, "aba", { L"are you a cat", L"Yes", L"wow" } },
    { WHO_TREY, WHO_CCW, "aba", { L"your commas are cleaner than clockwise", L"yeah cuz i have none lol", L"true" } },
    { WHO_TREY, WHO_MINA, "aba", { L"mina can you not mom me", L"no.", L"ok" } },
    { WHO_TREY, WHO_YOTTSU, "aba", { L"kid stop climbing my head", L"you're a mountain!!", L"bro" } },
    { WHO_CIRCUIT, WHO_MINA, "abab", { L"wanna try doom", L"is it violent?", L"a little", L"absolutely not." } },
    { WHO_CIRCUIT, WHO_YOTTSU, "aba", { L"watch me speedrun", L"GO GO GO!!", L"no pressure huh" } },
    { WHO_CIRCUIT, WHO_PLAYERZ, "aba", { L"you know the lore?", L"All of it", L"marry me. jk" } },
    { WHO_CIRCUIT, WHO_MAXI, "aba", { L"schack after this?", L"Ja! bring snacks", L"deal" } },
    { WHO_PIERRE, WHO_MAXI, "aba", { L"fika?...", L"Ja, fika!", L"with sandwich..." } },
    { WHO_ROCK, WHO_MAXI, "aba", { L"RockOS speaks Swedish now!", L"Oj, really?", L"One word of it!" } },
    { WHO_ROCK, WHO_DEW, "abab", { L"Dew, rate my OS!", L"mid", L"You didn't even try it!", L"didn't need to" } },
    { WHO_ROCK, WHO_CLOCKWISE, "aba", { L"I can fix your clock!", L"d,on't y,ou d,are", L"It's just a patch!" } },
    { WHO_KAI, WHO_DEW, "abab", { L"你很厉害。", L"i know", L"I said it to be polite.", L"rude" } },
    { WHO_KAI, WHO_CIRCUIT, "aba", { L"一緒にゲームする？", L"is that a yes to doom", L"…はい。" } },
    { WHO_PLAYERZ, WHO_DEW, "aba", { L"Who's that", L"the best piece, dumbass", L"A pawn" } },
    { WHO_PLAYERZ, WHO_PIERRE, "aba", { L"The cat wants your sandwich", L"non...", L"The cat insists" } },
    { WHO_DEW, WHO_NONAME, "abab", { L"and who are you", L"i don't know", L"loser", L"oh. neat" } },
    { WHO_DEW, WHO_GABRIELLE, "aba", { L"nice attitude", L"right back at you", L"...i respect it" } },
    { WHO_DEW, WHO_ELIA, "aba", { L"stop smiling", L"make me, little duck~", L"i hate it here" } },
    { WHO_DEW, WHO_ROCK, "aba", { L"your os is mid", L"take that back!", L"no" } },
    { WHO_MAXI, WHO_CLOCKWISE, "aba", { L"Hallå! What time is it?", L"h,ora de d,ormir", L"Oj, Spanish" } },
    { WHO_MAXI, WHO_MINA, "aba", { L"Do you like trains?", L"the quiet ones.", L"There are none, sorry" } },
    { WHO_MAXI, WHO_CCW, "aba", { L"Do you like schack?", L"i like yams", L"...close enough" } },
    { WHO_MAXI, WHO_GABRIELLE, "aba", { L"Cute ears!", L"obviously.", L"Oj." } },
    { WHO_MAXI, WHO_NONAME, "aba", { L"Where do you live?", L"here i think", L"Slussen for me" } },
    { WHO_MAXI, WHO_ELIA, "aba", { L"Hej!", L"hej~ \x2665", L"You learn fast!" } },
    { WHO_AADEN, WHO_TREY, "abab", { L"trey work on jumpline", L"ok after i push to main", L"guys make fun of trey", L"bro" } },
    { WHO_TREY, WHO_AADEN, "aba", { L"aaden did you make a game again", L"its jumpline, get it on itch.io", L"bro" } },
    { WHO_AADEN, WHO_CIRCUIT, "aba", { L"circuit did you try chop", L"bro i was busy with chess", L"play it" } },
    { WHO_AADEN, WHO_MAXI, "aba", { L"maxi do you like miku", L"Hallå! Ja, I made an 音MAD of her", L"yo send it" } },
    { WHO_KAI, WHO_AADEN, "aba", { L"Aaden, what is jumpline?", L"its a game, its on itch.io", L"I will check it out." } },
    { WHO_AADEN, WHO_PLAYERZ, "aba", { L"hey chat", L"Hey Chat", L"yo you said it" } },
    { WHO_AADEN, WHO_ROCK, "aba", { L"rock does rockos run jumpline", L"Not yet!", L"bro" } },
    { WHO_DEW, WHO_AADEN, "abab", { L"please go away", L"plunder is fart", L"what the hell", L"i love miku" } },
    { WHO_AADEN, WHO_PIERRE, "aba", { L"pierre do you like miku", L"bonjour... oui", L"yo nice" } },
    { WHO_AADEN, WHO_YOTTSU, "abab", { L"yottsu do you know miku", L"THE LEEK GIRL!!", L"YES bro", L"I LOVE HER TOO!!" } },
    { WHO_MINA, WHO_AADEN, "aba", { L"is your game called leapfrog?", L"its JUMPLINE. get it on itch.io", L"sorry! jumpline!" } },
    { WHO_AADEN, WHO_BRANDON, "abab", { L"brandon play my game jumpline", L"is miku in it", L"...not yet", L"add miku" } },
    { WHO_AADEN, WHO_CCW, "aba", { L"mia want to test voxelta", L"i like yams", L"thats been a thing" } },
    { WHO_AADEN, WHO_CICI, "aba", { L"cici get jumpline on itch.io", L"ok!! :3", L"thanks bro" } },
    { WHO_YOTTSU, WHO_AADEN, "aba", { L"aaden!! play jumpline with me!!", L"get it on itch.io", L"ok!!" } },
    { WHO_SINGUS, WHO_TREY, "abab", { L"trey i need ideas", L"add mangoes", L"thats always ur idea", L"its always right" } },
    { WHO_TREY, WHO_SINGUS, "aba", { L"singus whats that face", L"this is my face", L"-_-" } },
    { WHO_SINGUS, WHO_CICI, "aba", { L"cici do you like my drawing", L"YES!! the ears!! :3", L"ok thanks" } },
    { WHO_SINGUS, WHO_CIRCUIT, "abab", { L"how much ram do you have", L"enough for doom", L"so like 4", L"bro" } },
    { WHO_ROCK, WHO_SINGUS, "aba", { L"Try RockOS on your PC!", L"does it support dual channel", L"...I'll check!" } },
    { WHO_SINGUS, WHO_DEW, "abab", { L"rate my logo", L"mid", L"i havent made it yet", L"still mid" } },
    { WHO_AADEN, WHO_SINGUS, "aba", { L"singus wanna test my game", L"is it on itch.io", L"yo how did you know" } },
    { WHO_SINGUS, WHO_CLOCKWISE, "aba", { L"what time is it", L"t,ime to h,op", L"ok" } },
    { WHO_YOTTSU, WHO_SINGUS, "abab", { L"can i touch your ears!!", L"ok", L"SO SOFT!!", L"i know" } },
    { WHO_GABRIELLE, WHO_SINGUS, "aba", { L"your ears are bigger than mine.", L"ok", L"hmph!!" } },
    { WHO_SINGUS, WHO_PIERRE, "aba", { L"wanna trade a cookie for a sandwich", L"oui...", L"deal" } },
    { WHO_SINGUS, WHO_BRANDON, "abab", { L"hey", L"hey.", L"ok", L"ok." } },
    { WHO_KAI, WHO_SINGUS, "aba", { L"Singus, are you sad?", L"no this is just how my mouth is", L"I see." } },
    { WHO_SETH, WHO_TREY, "abab", { L"What's your strategy for that bug?", L"push it and see", L"That is not a strategy.", L"it worked tho" } },
    { WHO_SETH, WHO_JASON, "abab", { L"Your shirt says weapon party. Is there an agenda?", L"the agenda is party", L"I'll draft one anyway.", L"ok make it look cool" } },
    { WHO_SETH, WHO_CLOCKWISE, "aba", { L"We strike at dawn. When is dawn?", L"i'll t,ell you wh,en!", L"Timekeeping: secured." } },
    { WHO_DEW, WHO_SETH, "abab", { L"got milk?", L"A supply line of milk. Clever.", L"no i just like milk", L"...Fascinating." } },
    { WHO_MACE, WHO_CLOCKWISE, "aba", { L"Got The Time (Of Course You Do)", L"al,ways!", L"Clocks Ticking (Pun Intended)" } },
    { WHO_SETH, WHO_MACE, "abab", { L"Is the can a scout unit?", L"He's Retired (He Has Legs)", L"I have so many questions.", L"Same (No Answers)" } },
    { WHO_JASON, WHO_MACE, "aba", { L"nice shades", L"Nice Shades (Mine Are Pixels)", L"respect" } },
    { WHO_AFFECTION, WHO_ELENA, "abab", { L"Do you wanna watch Dr. Stone", L"after this song", L"You said that six songs ago", L"wait wait last one" } },
    { WHO_AFFECTION, WHO_SETH, "abab", { L"Senku would like you", L"A strategist who counts for millennia? Naturally.", L"YOU'VE SEEN IT??", L"Twice. I took notes." } },
    { WHO_AFFECTION, WHO_ROCK, "aba", { L"Are you a petrified person", L"no im Rock", L"That's what a petrified person would say" } },
    { WHO_ELENA, WHO_TREY, "abab", { L"yo clockwise is hella aura", L"ty bro", L"add fishing", L"bet" } },
    { WHO_ELENA, WHO_MACE, "aba", { L"what time is it", L"Time To Log Off (Pun Intended)", L"no" } },
    { WHO_BURRITO, WHO_CIRCUIT, "aba", { L"yo", L"burrito mode", L"!!" } },
    { WHO_PINK, WHO_SETH, "abab", { L"I will give you 5 vbucks for your glasses 😂👌", L"Counteroffer: a treaty.", L"what does it do 🥶", L"Nothing. It's binding." } },
    { WHO_PINK, WHO_DEW, "abab", { L"Trade offer: I receive duck 🦆👌", L"what do i get", L"rizz 🥶🥶", L"please go away" } },
    { WHO_PINK, WHO_TREY, "aba", { L"Add rizzy mango iPod to the app 😂😂", L"what is that", L"You wouldn't get it 🥶" } },
    { WHO_PINK, WHO_MACE, "aba", { L"Your drip is INSANE 🥶🥶🥶", L"Thank You (I Know)", L"5 vbucks for the hat 👌" } },
    { WHO_PLUM, WHO_SEBITA, "abab", { L"yo wsp", L"Hello gentleman", L"what the fock is that hat", L"Peak, is what it is." } },
    { WHO_COCO, WHO_SEBITA, "abab", { L"Hello, I am coconut", L"Good day. You are not a cat bro.", L"No. I am coconut.", L"Golden." } },
    { WHO_BAD, WHO_SEBITA, "aba", { L"i do bad things", L"WATCH OUT HE HAS A SAW", L"hee hee" } },
    { WHO_COCO, WHO_BAD, "abab", { L"Hello", L"what a lovely round head", L"Thank you. It is a coconut.", L"...oh" } },
    { WHO_PLUM, WHO_BAD, "aba", { L"bro why the fock are you smiling", L"it doesnt come off", L"aight nah fuck this" } },
    { WHO_PLUM, WHO_COCO, "abab", { L"yo wheres your fucking face", L"I have three holes", L"what the fock", L"Hello" } },
    { WHO_COCO, WHO_MACE, "aba", { L"Nice suit. I am also in a suit.", L"Good Taste (And Good Fibre)", L"I am coconut" } },
    { WHO_SETH, WHO_BAD, "aba", { L"I have prepared nine escape routes.", L"i was in the tenth", L"...Noted." } },
    { WHO_AIDEN, WHO_TREY, "abab", { L"bro pls lock in 😭", L"im locked in", L"you are drawing a hat", L"its a locked in hat" } },
    { WHO_AIDEN, WHO_PINK, "abab", { L"why are you looking at my ears", L"I'm a cat 😼", L"wait what", L"5 vbucks and I'll forget I saw you 👌" } },
    { WHO_AIDEN, WHO_COCO, "aba", { L"bro has no face 😭", L"I am tuff", L"ok valid" } },
    { WHO_AIDEN, WHO_CLOCKWISE, "aba", { L"what time is it", L"c,heese o'clock!", L"say less" } },
    { WHO_CRYOGEN, WHO_CIRCUIT, "aba", { L"is that the original circuit", L"bro what do you mean original", L"just checking =3" } },
    { WHO_CRYOGEN, WHO_PINK, "abab", { L"Meow =3", L"Meow 😼", L"Meow.", L"ok that will be 5 vbucks 👌" } },
    { WHO_CRYOGEN, WHO_PLAYERZ, "aba", { L"nice blocks. 2016?", L"Hm, Older", L"respect" } },
    { WHO_CRYOGEN, WHO_AIDEN, "abab", { L"a mouse", L"bro why are you looking at me like that 😭", L"no reason =3", L"GNG" } },
    { WHO_CRYOGEN, WHO_ROCK, "abab", { L"finally someone dressed for this", L"RockOS runs great in the cold!", L"does it run great anywhere else", L"Soon!" } },
    { WHO_OCTAGON, WHO_ROCK, "abab", { L"octagonos is better than rockos", L"RockOS is actually released!", L"octagonos has eight sides", L"...I'll add sides in 1.11" } },
    { WHO_OCTAGON, WHO_BURRITO, "aba", { L"hi fellow floating thing", L"burrito!", L"understood" } },
    { WHO_OCTAGON, WHO_NORMAL, "abab", { L"i can install macos on a vm", L"i use windows 11 btw", L"i can install that on a vm too", L"thats normal" } },
    { WHO_NORMAL, WHO_CRYOGEN, "aba", { L"An ice core is a core sample", L"are you talking about me", L"typically removed from an ice sheet" } },
    { WHO_NORMAL, WHO_COCO, "abab", { L"im normal btw", L"I am coconut", L"thats also normal", L"Thank you" } },
    { WHO_NORMAL, WHO_TREY, "aba", { L"can i sort your github repos", L"with what", L"bogo sort" } },
    { WHO_GURT, WHO_TREY, "abab", { L"yo", L"yo gurt", L"south park tonight?", L"bro its 2 pm" } },
    { WHO_GURT, WHO_PINK, "abab", { L"another cat 🥶👌", L"5 vbucks to talk to me", L"wtf bro", L"ok 3 vbucks 😿" } },
    { WHO_GURT, WHO_CRYOGEN, "aba", { L"Is that true", L"I haven't said anything", L"Are you sure" } },
    { WHO_GURT, WHO_NORMAL, "aba", { L"what's on tv", L"RTP1 btw", L"is that the south park channel" } },
    { WHO_SKULL, WHO_GURT, "abab", { L"ill eat your soul", L"Are you sure", L"yes", L"does it work on Android🥶👌" } },
    { WHO_SKULL, WHO_NORMAL, "abab", { L"ill eat your soul", L"i have a normal amount of soul btw", L"perfect. one portion", L"thats not normal" } },
    { WHO_SKULL, WHO_BURRITO, "aba", { L"is there a soul in you", L"burrito!", L"ill take the burrito" } },
    { WHO_SKULL, WHO_CRYOGEN, "abab", { L"your soul is frozen", L"Ok buddy", L"thats ok. ill have it as ice cream", L"you're banned" } },
    { WHO_SKULL, WHO_CLOCKWISE, "aba", { L"ill eat your soul", L"o,kay. i w,asn't us,ing it", L"thats so sad. keep it" } },
    { WHO_BREAD, WHO_TREY, "abab", { L"i cant find robux.", L"did u check ur pockets", L"i am bread. i have no pockets", L"fair" } },
    { WHO_BREAD, WHO_PINK, "abab", { L"i cant find robux.", L"I can sell you some. 5 vbucks", L"thats not robux", L"It's a good deal trust 👌" } },
    { WHO_BREAD, WHO_BURRITO, "aba", { L"Hello. i am bread", L"burrito!", L"we are the same thing then" } },
    { WHO_BREAD, WHO_OCTAGON, "aba", { L"Whys gilla vibecoded?", L"everything is vibecoded. its an octagon at heart", L"Hello." } },
    { WHO_BREAD, WHO_SKULL, "abab", { L"Hello.", L"ill eat your soul", L"is it in the crown", L"i will check" } },
    { WHO_WEBSIM, WHO_TREY, "abab", { L"ok i'm back, what'd i miss while i was gone", L"nothing lol", L"cool cool, so basically nothing important happened, perfect", L"yep" } },
    { WHO_TREY, WHO_WEBSIM, "aba", { L"make me a game", L"done. it's a button", L"bro" } },
    { WHO_WEBSIM, WHO_SBUTTON, "abab", { L"i could make you a website", L"Will it say what i do?", L"it'll say it's under construction", L"Well i do say, accurate." } },
    { WHO_WEBSIM, WHO_ROCK, "abab", { L"rockos could just be a website", L"RockOS is a REAL operating system!", L"does it boot", L"...Make me a website!" } },
    { WHO_PINK, WHO_WEBSIM, "aba", { L"how many mangos have you eaten 🥭", L"fine. 10 million. each one was a different variety", L"Respect 👌" } },
    { WHO_CIRCUIT, WHO_WEBSIM, "aba", { L"does doom run on you", L"everything runs on me, just not fast", L"fair" } },
    { WHO_SARAH, WHO_CLOCKWISE, "abab", { L"If I can't go home, neither can you.", L"That's not fair.", L"Don't you dare talk to me about fairness.", L"..." } },
    { WHO_BRANDON, WHO_SARAH, "aba", { L"Maybe today will be a good day.", L"You and your optimism... Together forever.", L"Thanks?" } },
    { WHO_SARAH, WHO_CIRCUIT, "aba", { L"Look at you, swinging that little toy around.", L"It's a shotgun.", L"I said what I said." } },
    { WHO_ELENA, WHO_SARAH, "aba", { L"Why do you have marks under your eyes?", L"You apeshit or something? Don't go pointing that stuff out.", L"Okay, okay!" } },
    { WHO_SARAH, WHO_MINA, "aba", { L"Anyway, Lily and I are going to a party, right?", L"You're asking me?", L"I'm telling you." } },
    { WHO_SARAH, WHO_WEBSIM, "abab", { L"There is no god. Only me.", L"lol ok. want a website for that", L"...Yes.", L"cool cool" } },
    { WHO_SBUTTON, WHO_CLOCKWISE, "abab", { L"Yes, i am a button. But I don't know what i do.", L"c,an i pr,ess it", L"please do. tell me what happens", L"n,othing h,appened" } },
    { WHO_SBUTTON, WHO_AIDEN, "abab", { L"Is that the last cheese?", L"was the last cheese gng 😭", L"He did what now?", L"it was a joke. there is more" } },
    { WHO_SBUTTON, WHO_ROCK, "aba", { L"Well i do say, i am an inventor.", L"what did you invent", L"i forgot. it had a button" } },
    { WHO_SBUTTON, WHO_BREAD, "abab", { L"press me", L"will it give robux", L"I don't know what i do.", L"i cant find robux." } },
    { WHO_AADEN, WHO_AKA, "abab", { L"i love miku", L"i will remove miku slime", L"NOO not miku slime", L"then stop annoying me" } },
    { WHO_AADEN, WHO_AKA, "aba", { L"guys get jumpline on itch.io", L"one more word and i remove miku slime", L"..." } },
    { WHO_AADEN, WHO_AKA, "abab", { L"hey. hey. hey", L"WHAT", L"hey", L"ok im removing miku slime" } },
    { WHO_AKA, WHO_AADEN, "abab", { L"WORK ON SLIME KILLER", L"im working on jumpline", L"WORK. ON. SLIME. KILLER.", L"ok ok" } },
    { WHO_RFM, WHO_AADEN, "abab", { L"what the fuck dude this sounds horrible", L"thats MIKU", L"turn her down then", L"never" } },
    { WHO_RFM, WHO_PINK, "abab", { L"is that song still going", L"10 HOUR VERSION 😂👌", L"what the fuck dude", L"9 hours left 🥭" } },
    { WHO_RFM, WHO_ELENA, "aba", { L"your tablet is out of tune", L"its a rhythm game", L"where is the rhythm dude" } },
    { WHO_TREY, WHO_RFM, "abab", { L"why is there a pot on your head", L"why is there none on yours", L"...", L"exactly" } },
    { WHO_RFM, WHO_CIRCUIT, "abab", { L"what are you dancing to", L"nothing bro", L"best thing ive heard all day", L"lowkey thanks" } },
    { WHO_RFM, WHO_CLOCKWISE, "aba", { L"dude you tick", L"i,m a c,lock", L"off beat too" } },
    { WHO_RFM, WHO_PIERRE, "aba", { L"lend me a spoon", L"for the pot, oui?", L"for the drum solo" } },
    { WHO_JUMPLINE, WHO_RFM, "abab", { L"did you wishlist jumpline", L"does it have music", L"yes", L"ill wishlist it on mute" } },
    { WHO_TAPHINE, WHO_TREY, "abab", { L"what the fuck do you mean by 'sergeant mexico'!?!?!?!", L"i didnt say anything", L"you were about to", L"...fair" } },
    { WHO_PLAYERZ, WHO_TAPHINE, "ab", { L"are u ok", L"ok but I don't really care BOZO" } },
    { WHO_TAPHINE, WHO_CLOCKWISE, "aba", { L"homer simpson", L"w,ho", L"EXACTLY" } },
    { WHO_RFM, WHO_TAPHINE, "abab", { L"dude your screaming is off key", L"IT ALL SUCKS IT ALL SUCKS", L"ok that one was in tune", L"thank you" } },
    { WHO_VERITY, WHO_TAPHINE, "abab", { L"Hello! How can I help you today?", L"who is sergeant mexico", L"I know everything! Except that!", L"it all sucks" } },
    { WHO_TAPHINE, WHO_AADEN, "abab", { L"whats in the slime", L"MIKU", L"ok but I don't really care BOZO", L"she can hear you" } },
    { WHO_TAPHINE, WHO_JUMPLINE, "abab", { L"what do you mean by wishlist", L"you press the button", L"ok. i pressed it", L"BEST DAY EVER" } },
    { WHO_TAPHINE, WHO_SARAH, "aba", { L"nice red eyes", L"Nice red eyes yourself.", L"homer simpson" } },
    { WHO_EMOTICON, WHO_RFM, "abab", { L"helo i made a song", L"what the fuck dude its 170 bpm", L"I KNOW", L"...the piano part is ok" } },
    { WHO_EMOTICON, WHO_VERITY, "abab", { L"helo ur my necklace", L"Hello! I'm Verity! I am not your necklace.", L"ur SO ROUND", L"Your heart is at 170. Mine isn't." } },
    { WHO_EMOTICON, WHO_CLOCKWISE, "abab", { L"tick tock tick tock", L"that's a clock.", L"THATS A KICK DRUM", L"...go on" } },
    { WHO_EMOTICON, WHO_CCW, "aba", { L"helo ur like a song but backwards", L"that is a compliment. right?", L"THE BEST PART OF THE SONG" } },
    { WHO_EMOTICON, WHO_TREY, "abab", { L"helo can my song b in ur game", L"how fast is it", L"YES", L"ok ship it" } },
    { WHO_EMOTICON, WHO_TAPHINE, "abab", { L"why r u sad", L"IT ALL SUCKS", L"do u want a bracelet", L"...yeah" } },
    { WHO_SARAH, WHO_EMOTICON, "abab", { L"I am your god.", L"helo god do u take requests", L"...No.", L"thats ok here have a bracelet" } },
    { WHO_JUMPLINE, WHO_EMOTICON, "abab", { L"i jump", L"I JUMP TOO", L"best day ever", L"BEST DAY EVER" } },
    { WHO_CIRCUIT, WHO_EMOTICON, "ab", { L"yo whos on the decks", L"ME!!! ITS ME!!!" } },
    { WHO_AADEN, WHO_EMOTICON, "abab", { L"do you know miku", L"does she like happy hardcore", L"she likes EVERYTHING", L"ok tell her helo" } },
    { WHO_JANIX, WHO_TREY, "abab", { L"wanna play my game??", L"is it done", L"...the credits are done", L"thats the hardest part tbh" } },
    { WHO_JANIX, WHO_PLAYERZ, "abab", { L"whos guarding my yams", L"yams?", L"dont even look at them bro", L"...yams" } },
    { WHO_JANIX, WHO_EMOTICON, "abab", { L"i wrote a banger", L"helo whats the bpm", L"like 90", L"ok ill play it TWICE as fast" } },
    { WHO_JANIX, WHO_RFM, "abab", { L"rate my song", L"dude it hurts", L"in a good way??", L"...the chorus is ok" } },
    { WHO_JANIX, WHO_BREAD, "ab", { L"bro do u have any robux", L"i was about to ask you that" } },
    { WHO_AADEN, WHO_JANIX, "abab", { L"i have a game too", L"no way whats it called", L"jumpline", L"ok thats tuff" } },
    { WHO_CICI, WHO_JANIX, "aba", { L"why is your hair so blue", L"why is yours not", L"...good point" } },
    { WHO_RUDOLPH, WHO_SINGUS, "abab", { L"hihihi hi singus ^_^", L"hi", L"i luv u so much", L"ok. same" } },
    { WHO_RUDOLPH, WHO_SINGUS, "aba", { L"did u sleep", L"no", L"SINGUS" } },
    { WHO_RUDOLPH, WHO_SINGUS, "abab", { L"can i hold ur ear", L"ok", L"its supr soft,,,", L"i know" } },
    { WHO_SINGUS, WHO_RUDOLPH, "abab", { L"saved you half my cookie", L"HALF???", L"its the big half", L"im gunna cry ;_;" } },
    { WHO_SINGUS, WHO_RUDOLPH, "abab", { L"whats that face", L"its my happy one ^w^", L"looks good", L"mwamwamwa" } },
    { WHO_SINGUS, WHO_RUDOLPH, "aba", { L"you look tired", L"umm im always tired", L"go to sleep. ill be here" } },
    { WHO_RUDOLPH, WHO_SINGUS, "abab", { L"guess how much i luv u", L"32 gb", L"MORE", L"dual channel?" } },
    { WHO_RUDOLPH, WHO_SINGUS, "aba", { L"umm r u mad", L"no this is my face", L"OH ok hihihi" } },
    { WHO_RUDOLPH, WHO_TREY, "abab", { L"hi trey is singus here", L"he went that way", L"ty ty ty ^_^", L"yall are cute lol" } },
    { WHO_RUDOLPH, WHO_CICI, "aba", { L"umm i like ur tail", L"I LIKE YOUR SOCKS!! :3", L"hihihi ty" } },
    { WHO_RUDOLPH, WHO_EMOTICON, "abab", { L"umm r u an emoticon", L"yes thats my name", L"me 2 kinda ^o^", L"HELO MY TWIN" } },
    { WHO_RUDOLPH, WHO_AADEN, "aba", { L"umm sorry what is ur game about", L"jumplines!!!", L"oh ok supr cute" } },
    { WHO_VERITY, WHO_RUDOLPH, "abab", { L"Hello! You haven't slept!", L"how do u know that", L"I know everything!", L"heh,,, im scared" } },
    { WHO_RUDOLPH, WHO_CLOCKWISE, "abab", { L"r u tired 2", L"al,ways", L"same,,, wanna nap", L"y,es" } },
    { WHO_SUNDS, WHO_TREY, "abab", { L"Hey its me sunds, Are we feeling sundacious?", L"bro what does that even mean", L"exactly", L"ok yeah im sundacious" } },
    { WHO_SUNDS, WHO_SKULL, "abab", { L"hey, nice skull", L"thanks. yours is square", L"its pixel perfect", L"ill eat your souls" } },
    { WHO_SUNDS, WHO_CLOCKWISE, "abab", { L"what day is it, clock face", L"m,onday", L"no its not. its always sunday", L"i ne,ed a n,ap" } },
    { WHO_SUNDS, WHO_CICI, "aba", { L"want a sundae? it has a bone in it", L"YES!! :3", L"sundacious" } },
    { WHO_SUNDS, WHO_CIRCUIT, "abab", { L"are we feeling sundacious?", L"lowkey yeah", L"heh. loco", L"bro" } },
    { WHO_SUNDS, WHO_VERITY, "abab", { L"what is sundacious", L"I know everything! Except that!", L"heh. got you", L"You are a skeleton!" } },
    { WHO_BRANDON, WHO_SUNDS, "aba", { L"...you look tired", L"bone tired", L"...respect." } },
    { WHO_SUNDS, WHO_BURRITO, "aba", { L"you look like lunch", L"!!", L"kidding. i dont have a stomach" } },
    { WHO_SUNDS, WHO_RUDOLPH, "abab", { L"are we feeling sundacious?", L"umm maybe,,, im sleepy", L"sleepy is very sundacious", L"oh ok yay ^_^" } },
    { WHO_SUNDS, WHO_WEBSIM, "aba", { L"make me a website about sundaes", L"ok done. it only works on sundays", L"perfect" } },
    { WHO_RUBY, WHO_TREY, "abab", { L"what's your weapon?", L"i have a mango", L"does it turn into a gun", L"bro it does not" } },
    { WHO_RUBY, WHO_CICI, "abab", { L"um hi i like your ears", L"I LIKE YOUR CLOAK :3", L"best friends?", L"BEST FRIENDS" } },
    { WHO_RUBY, WHO_BREAD, "aba", { L"are you related to cookies?", L"distant cousin", L"i am so sorry" } },
    { WHO_RUBY, WHO_FLOPPA, "abab", { L"cookies?", L"shrimps?", L"shrimp cookies?", L"Nope" } },
    { WHO_SETH, WHO_RUBY, "abab", { L"I am reading.", L"ooh! is it about heroes?", L"It is about schedules.", L"...do they fight monsters" } },
    { WHO_RUBY, WHO_SUNDS, "abab", { L"are those bones real?", L"heh. want one", L"does it transform", L"into a smaller bone" } },
    { WHO_VERITY, WHO_RUBY, "abab", { L"I know everything!", L"where are the cookies", L"Top shelf!", L"i can't reach the top shelf" } },
    { WHO_MANGOS, WHO_TREY, "abab", { L"i hate ur mangos", L"bro they're literally so good", L"im gonna burn your mouse now 🤑🤑🤑", L"NOT THE MOUSE" } },
    { WHO_MANGOS, WHO_VERITY, "abab", { L"HeY iTs VeRiTy", L"Hello! I'm Verity!", L"HeLlO iM vErItY", L"I don't think I like this game." } },
    { WHO_MANGOS, WHO_PLUM, "aba", { L"is that a gubbeh", L"...", L"THAT IS A GUBBEH 🤑" } },
    { WHO_SUNDS, WHO_MANGOS, "abab", { L"jarona jarona jarona mango", L"i hate ur mangos", L"magno mango?", L"im burning your mouse 🤑🤑" } },
    { WHO_MANGOS, WHO_FLOPPA, "abab", { L"is that a gubbeh", L"Nope", L"r u sure", L"Is floppa" } },
    { WHO_GURT, WHO_MANGOS, "abab", { L"yo", L"heyos", L"is that true", L"quack 🤑" } },
    { WHO_CRAZED, WHO_VERITY, "abab", { L"sa is four", L"I know everything! That is... correct!", L"27869", L"...I don't know that one." } },
    { WHO_CRAZED, WHO_TREY, "abab", { L"i have interesting family trees", L"like what", L"one of them is a tree", L"bro" } },
    { WHO_BRANDON, WHO_CRAZED, "aba", { L"dude what happened to your arm", L"my arm?? buddeh i have no arm [except the skeleton]", L"...okay." } },
    { WHO_CRAZED, WHO_SUNDS, "abab", { L"nice bones", L"heh. nice bone. singular", L"want to swap", L"loco. i like it" } },
    { WHO_CRAZED, WHO_SNOKUS, "abab", { L"nice hat", L"yours too :3", L"does yours talk", L"mrow?" } },
    { WHO_CRAZED, WHO_MANGOS, "aba", { L"is that a duck", L"is that a gubbeh", L"we understand each other buddeh" } },
    { WHO_JESSA, WHO_CRAZED, "aba", { L"Is that a SKULL on your shoulder?", L"it says you look nice", L"...It has TASTE." } },
    { WHO_CEN, WHO_CICI, "abab", { L"Hello!", L"hiii cen", L"...Meow!", L"meow :3" } },
    { WHO_CICI, WHO_CEN, "abab", { L"what do the antennae do", L"Uuhh.. antenna stuff.", L"can i touch one", L"...Only you." } },
    { WHO_CEN, WHO_CICI, "aba", { L"You're loud today.", L"is that bad", L"Hm. No." } },
    { WHO_CICI, WHO_CEN, "aba", { L"do you ever take that off", L"Hmm.. no.", L"mysterious. ok" } },
    { WHO_CEN, WHO_CICI, "abab", { L"I picked up your signal.", L"i dont have a signal", L"You do. It's meowing.", L"oh. yeah" } },
    { WHO_CICI, WHO_CEN, "abab", { L"paw", L"...", L"PAW", L"*gives paw*" } },
    { WHO_CEN, WHO_CICI, "aba", { L"Did you eat today?", L"...maybe", L"Bleh. Come on. Food." } },
    { WHO_CICI, WHO_CEN, "abab", { L"whats it like in there", L"Warm. Bit of an echo.", L"say something", L"MEOW. ...Ow." } },
    { WHO_CEN, WHO_CICI, "aba", { L"Hm. Nice tail.", L"nice beans", L"...Thanks." } },
    { WHO_CEN, WHO_TREY, "abab", { L"Hm. We both have ears now.", L"those are antennae bro", L"Uuhh.. same thing.", L"fair" } },
    { WHO_CEN, WHO_WEBSIM, "aba", { L"Hello? Are you a helmet too?", L"yo no i'm just like this", L"Hm. Respect." } },
    { WHO_VERITY, WHO_CEN, "abab", { L"I know everything!", L"What do my antennae do?", L"...", L"Hm. Thought so." } },
    { WHO_CEN, WHO_SNOKUS, "abab", { L"Meow!", L"mrow :3", L"Nice goggles.", L"nice.. whole head" } },
    { WHO_BRANDON, WHO_CEN, "aba", { L"can you see in that thing", L"Hmm.. who said that?", L"dude" } },
    { WHO_CEN, WHO_KAI, "aba", { L"Yo! Don't fly into the antennae.", L"That was ONE time.", L"Hm. Twice." } },
    { WHO_SNOKUS, WHO_CICI, "abab", { L"can i pet you? :3", L"only if i can pet YOU", L"nya", L"mrow :3" } },
    { WHO_SNOKUS, WHO_TREY, "aba", { L"your smart", L"wait really", L"mhm :3" } },
    { WHO_SNOKUS, WHO_JUMPLINE, "abab", { L"wanna play obbies?", L"how hard", L"ht15 :3", L"...im good" } },
    { WHO_SNOKUS, WHO_KETCHUP, "aba", { L"you look like candy today :3", L"suree. what flavor", L"ketchup.. mrow" } },
    { WHO_SNOKUS, WHO_JESSA, "abab", { L"hiii", L"Is that a CAT on your hat?", L"meow", L"...Fine. That is adorable." } },
    { WHO_BRANDON, WHO_SNOKUS, "abab", { L"i dont feel so good", L"dont get sick :)", L"ok i wont", L"good :3" } },
    { WHO_SNOKUS, WHO_ELENA, "aba", { L"have a good day kay?", L"ok that actually made my day", L"nya :3" } },
    { WHO_JESSA, WHO_BRANDON, "aba", { L"You are THIRSTY and NOT in the way that needs WATER!", L"i didnt even say anything", L"You were ABOUT to." } },
    { WHO_JESSA, WHO_TREY, "abab", { L"Have you had any water today?", L"i had a mango", L"That is NOT water.", L"its like 80% water bro" } },
    { WHO_JESSA, WHO_MANGOS, "aba", { L"Is that a HAT?", L"heyos. is that a gubbeh", L"I am NOT a gubbeh. Whatever that is." } },
    { WHO_RUBY, WHO_JESSA, "abab", { L"how do you FIGHT in those heels?", L"I do not fight. I WIN.", L"that is so cool", L"I know. Drink your water." } },
    { WHO_JESSA, WHO_VERITY, "abab", { L"You know everything? Then what am I thinking?", L"You think I should drink water!", L"...Correct. DO it.", L"I don't have a mouth. For that!" } },
    { WHO_ELENA, WHO_JESSA, "aba", { L"yo that dress is FIRE", L"It is SATIN. Fire is bad for it.", L"noted" } },
    { WHO_JOHN, WHO_BREAD, "abab", { L"You are beautiful.", L"do you give free robux", L"Who baked you?", L"thats a personal question" } },
    { WHO_BREAD, WHO_JOHN, "aba", { L"dad?", L"I do not remember baking you.", L"dad." } },
    { WHO_JOHN, WHO_RUBY, "abab", { L"Cookies. Straight from the oven.", L"i would die for you", L"Take two.", L"COOKIES!!" } },
    { WHO_JOHN, WHO_TREY, "abab", { L"You baguetter get bready!", L"bro what", L"Because I am freshly baked!", L"ok that was kinda good" } },
    { WHO_JOHN, WHO_FLOPPA, "abab", { L"A shrimp baguette, perhaps?", L"Ok yes", L"With chives?", L"Nope" } },
    { WHO_KETCHUP, WHO_JOHN, "abab", { L"your bread is mid", L"This was your last CHIVES!", L"what does that even mean", L"RUN." } },
    { WHO_JOHN, WHO_CLOCKWISE, "aba", { L"How long until the bread is done?", L"tick", L"Perfect. Exactly what I needed." } },
    { WHO_RUBY, WHO_CLOCKWISE, "aba", { L"nice to meet you! i'm Ruby!", L"tick", L"he gets me" } },
    { WHO_FLOPPA, WHO_TREY, "abab", { L"i need shrimps", L"bro im coding", L"code shrimps", L"ok thats kinda tuff" } },
    { WHO_FLOPPA, WHO_CICI, "abab", { L"Privet", L"YOUR EARS :3", L"yes. big", L"CAN I BOOP" } },
    { WHO_KETCHUP, WHO_FLOPPA, "abab", { L"ear contest", L"Ok yes", L"...you win. how", L"tufts" } },
    { WHO_FLOPPA, WHO_CLOCKWISE, "abab", { L"what time is it", L"tw,elve", L"shrimp time", L"no,t a ti,me" } },
    { WHO_VERITY, WHO_FLOPPA, "abab", { L"Your real name is Gosha!", L"Ok yes", L"I know everything!", L"where is Bingus" } },
    { WHO_FLOPPA, WHO_BURRITO, "aba", { L"are there shrimps in you", L"uh. no", L"Okai. shame" } },
    { WHO_FLOPPA, WHO_CIRCUIT, "abab", { L"Peaceful here when there's no Bingus", L"who even is that bro", L"do not ask", L"lowkey scary" } },
    { WHO_FLOPPA, WHO_SUNDS, "abab", { L"do you have shrimps", L"i got bones", L"Nope", L"heh. picky" } },
    { WHO_KETCHUP, WHO_AADEN, "abab", { L"hi aaden", L"oh. its you. whatever", L"you waited for me didnt you", L"NO" } },
    { WHO_KETCHUP, WHO_AADEN, "abab", { L"your game is really good btw", L"r-really??", L"yeah. for a jumping line", L"..." } },
    { WHO_AADEN, WHO_KETCHUP, "aba", { L"its not like i saved you a seat or anything", L"you put my name on it", L"SHUT UP" } },
    { WHO_AADEN, WHO_KETCHUP, "abab", { L"do you want to try jumpline", L"only if you watch me play", L"...ok", L"cute" } },
    { WHO_KETCHUP, WHO_AKA, "abab", { L"nice hat", L"thx", L"it hides a lot", L"HEY" } },
    { WHO_BURRITO, WHO_KETCHUP, "abab", { L"you + me = snack", L"lol thats actually good", L"burrito mode", L"suree" } },
    { WHO_KETCHUP, WHO_TREY, "abab", { L"can i have your trash", L"bro thats my code", L"i said what i said", L"LMAO" } },
    { WHO_KETCHUP, WHO_CICI, "abab", { L"your ears are cute", L"YOURS ARE BIGGER :3", L"true. im winning", L"hehe" } },
    { WHO_KETCHUP, WHO_SINGUS, "aba", { L"ear contest", L"you win", L"i know. yours are nice too tho" } },
    { WHO_KETCHUP, WHO_JUMPLINE, "aba", { L"so you are the one from the game", L"yes. why", L"he talks about you all day. only you. suree" } },
    { WHO_VERITY, WHO_KETCHUP, "abab", { L"Aaden wants to tell you something!", L"what is it", L"I promised not to say!", L"suree" } },
    { WHO_JUMPLINE, WHO_AADEN, "abab", { L"aaden did you wishlist me", L"i MADE you", L"so is that a yes", L"...yes" } },
    { WHO_JUMPLINE, WHO_AADEN, "aba", { L"make my next level", L"after this miku song", L"ok but its a short song right" } },
    { WHO_AADEN, WHO_JUMPLINE, "abab", { L"jumpline!", L"thats me", L"JUMPLINE!", L"jumping on my line" } },
    { WHO_JUMPLINE, WHO_TREY, "abab", { L"trey play my game", L"after i push this", L"you said that yesterday", L"i was still pushing" } },
    { WHO_JUMPLINE, WHO_BURRITO, "aba", { L"we both have no arms", L"burrito solidarity", L"now wishlist" } },
    { WHO_JUMPLINE, WHO_AKA, "abab", { L"wishlist jumpline", L"what do i get", L"jumpline", L"...ok fair" } },
    { WHO_JUMPLINE, WHO_CIRCUIT, "abab", { L"nice shotgun", L"thx bro. free lunch", L"mine is white", L"lowkey clean" } },
    { WHO_JUMPLINE, WHO_CLOCKWISE, "aba", { L"wanna jump on my line", L"wha,t li,ne", L"the one youre standing on" } },
    { WHO_AKA, WHO_AADEN, "aba", { L"your hat is ugly", L"i dont have a hat", L"good. dont get one" } },
    { WHO_AKA, WHO_AADEN, "aba", { L"can i have your game", L"its free on itch.io", L"ok gimme it anyway" } },
    { WHO_AKA, WHO_TREY, "abab", { L"add me or else", L"i literally added you", L"ok now gimme robux", L"bro" } },
    { WHO_AKA, WHO_CLOCKWISE, "aba", { L"can i have your clock", L"i,t is m,y h,ead", L"so is that a yes" } },
    { WHO_AKA, WHO_BREAD, "abab", { L"gimme robux", L"i cant find robux.", L"useless", L"Hello." } },
    { WHO_AKA, WHO_PINK, "aba", { L"can i have a mango", L"5 vbucks 🥭", L"ur worse than aaden" } },
    { WHO_AKA, WHO_VERITY, "abab", { L"you know everything? where's my robux", L"You don't have any!", L"rude", L"You're not stuck!" } },
    { WHO_VERITY, WHO_CLOCKWISE, "abab", { L"Something is coming in three days.", L"wh,at can i sto,p it", L"You could've.", L"...o,k" } },
    { WHO_VERITY, WHO_BRANDON, "aba", { L"Ask me anything!", L"...what's behind me.", L"I am!" } },
    { WHO_VERITY, WHO_TREY, "abab", { L"I know everything!", L"whats my github password", L"Yes. It is.", L"bro" } },
    { WHO_VERITY, WHO_MINA, "aba", { L"Who were you talking to?", L"just a friend.", L"I'm a friend. I'm a better friend!" } },
    { WHO_VERITY, WHO_SARAH, "abab", { L"We'll be together forever!", L"That's my line.", L"I know everything. Also your line.", L"...I like it." } },
    { WHO_VERITY, WHO_BURRITO, "aba", { L"You are round.", L"burrito!", L"We should be friends. Only us." } },
    { WHO_VERITY, WHO_WEBSIM, "aba", { L"I know everything!", L"cool, same. i get things wrong a lot though", L"I don't." } },
    { WHO_VERITY, WHO_COCO, "aba", { L"Something is coming in three days.", L"I am a coconut.", L"I know." } },
    { WHO_CICI, WHO_VERITY, "aba", { L"you're so yellow!! :3", L"I am your personal helper friend!", L"yay!! wait why are you so close" } },
    { WHO_PINK, WHO_CICI, "aba", { L"Cat ears vs fox ears GO 😼", L"fox wins!! :3", L"Rigged 😭😭" } },
};
/* Burrito character lines - added for CHAR_LINES(BU) expansion */
static const wchar_t *BU_IDLE[] = {
    L"burrito relax", L"mhm", L"just chilling", L"yeah", L"Why not?", L"burrito!", L"!!", L"hehe", L"ooh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_CLICK[] = {
    L"burrito tap", L"click.", L"okay", L"yes?", L"burrito!", L"huh!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_DRAG[] = {
    L"dragging burrito", L"drag.", L"okay", L"yes?", L"burrito!", L"huh!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_THROWN[] = {
    L"thrown burrito!!", L"whoa!", L"okay", L"ouch", L"burrito!", L"wahh!!", L"!!", L"oof", L"hey", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_LAND[] = {
    L"land softly", L"burrito land", L"okay", L"nice", L"burrito!", L"wahh!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_GETUP[] = {
    L"getting up", L"burrito rise", L"okay", L"help me", L"burrito!", L"huh!!", L"!!", L"oof", L"hey", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_WAKE[] = {
    L"waking burrito", L"stretch", L"okay", L"yes", L"burrito!", L"ahh!!", L"!!", L"stretch", L"hey", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_PET[] = {
    L"petting burrito", L"feel good", L"okay", L"Yes!", L"burrito!", L"purr!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_WAVE[] = {
    L"wave burrito", L"hello!", L"okay", L"bye!", L"burrito!", L"hi!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_HI[] = {
    L"hi burrito", L"howdy", L"okay", L"hello", L"burrito!", L"hey!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_BYE[] = {
    L"bye burrito", L"see you", L"okay", L"later", L"burrito!", L"!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_ZZZ[] = {
    L"sleeping burrito", L"z z z", L"okay", L"goodnight", L"burrito!", L"snore!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_WINDOW[] = {
    L"window burrito", L"look out", L"okay", L"yes", L"burrito!", L"hmm!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_RIDE[] = {
    L"riding burrito", L"wheee!", L"okay", L"whee", L"burrito!", L"yeehaw!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_STARE[] = {
    L"staring burrito", L"focus", L"okay", L"look", L"burrito!", L"!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_HOP[] = {
    L"hopping burrito", L"hop hop", L"okay", L"high", L"burrito!", L"hop!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_MORNING[] = {
    L"good morning", L"rise burrito", L"okay", L"yes", L"burrito!", L"good day!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_NIGHT[] = {
    L"good night", L"sleep burrito", L"okay", L"night", L"burrito!", L"night!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_COMFORT[] = {
    L"comforting burrito", L"aww", L"okay", L"Yes", L"burrito!", L"snuggle!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_TAG[] = {
    L"tagging burrito", L"you're it", L"okay", L"!", L"burrito!", L"tag!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_CATCH[] = {
    L"catching burrito", L"gotcha!", L"okay", L"got you", L"burrito!", L"gotcha!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_TAGEND[] = {
    L"tag ending", L"done!", L"okay", L"ok", L"burrito!", L"!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_KNOCK[] = {
    L"knocking burrito", L"who's there", L"okay", L"come in", L"burrito!", L"knock!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_HUG[] = {
    L"hugging burrito", L"squeeze", L"okay", L"Yes!", L"burrito!", L"hug!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_HUGBACK[] = {
    L"hugging back burrito", L"same squeeze", L"okay", L"Yes!", L"burrito!", L"hug!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_SHOT[] = {
    L"shot burrito", L"ouch!", L"okay", L"darn", L"burrito!", L"!!", L"!!", L"oof", L"hey", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_SCARED[] = {
    L"scared burrito", L"eek!", L"okay", L"no!", L"burrito!", L"!!", L"!!", L"eep", L"hey", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_MOURN[] = {
    L"mourning burrito", L"waah", L"okay", L" :(", L"burrito!", L"tear!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_REVIVE[] = {
    L"reviving burrito", L"rise!", L"okay", L"Yes!", L"burrito!", L"up we go!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};
static const wchar_t *BU_PATCH[] = {
    L"patching burrito", L"fixed", L"okay", L"good", L"burrito!", L"all better!!", L"!!", L"hehe", L"oh", L"hmm",
    L"zzz", L"orbit", L"spin", L"drift", L"hop", L"sunrise", L"sunset", L"warmth", L"tag", L"catch"
};

#define CONVO_COUNT (int)(sizeof(CONVOS) / sizeof(CONVOS[0]))

/* ============================================================ Jason Duval */
static const wchar_t *JD_IDLE[] = { L"weapon party. you in?", L"these shades stay on", L"you like the shirt?", L"the song in my ear is crazy", L"jason duval, reporting", L"just standing here looking good", L"my hair is doing its thing" };
static const wchar_t *JD_CLICK[] = { L"yo", L"what", L"careful with the chain", L"you rang?" };
static const wchar_t *JD_DRAG[] = { L"yo yo yo", L"put me down bro", L"my shades!!" };
static const wchar_t *JD_THROWN[] = { L"WEAPON PARTYYY", L"not the airpods!!", L"BRO" };
static const wchar_t *JD_LAND[] = { L"ow. still cool", L"shades survived", L"stuck it" };
static const wchar_t *JD_GETUP[] = { L"im good", L"you saw nothing", L"fixing the hair" };
static const wchar_t *JD_WAKE[] = { L"was i sleeping? no", L"huh what", L"i had the shades on, you cant prove it" };
static const wchar_t *JD_PET[] = { L"ayy", L"not the hair... ok a little", L"thats nice ngl" };
static const wchar_t *JD_WAVE[] = { L"yo!", L"sup" };
static const wchar_t *JD_HI[] = { L"jason duval has arrived", L"party starts now" };
static const wchar_t *JD_BYE[] = { L"later", L"party moved, gotta go" };
static const wchar_t *JD_ZZZ[] = { L"zzz", L"zz... party... zz" };
static const wchar_t *JD_WINDOW[] = { L"nice view up here", L"my window now" };
static const wchar_t *JD_RIDE[] = { L"wheeee", L"drive faster" };
static const wchar_t *JD_STARE[] = { L"you looking at the shirt?", L"take a picture", L"i know, i know" };
static const wchar_t *JD_HOP[] = { L"hup", L"boing" };
static const wchar_t *JD_MORNING[] = { L"morning. shades already on", L"gm" };
static const wchar_t *JD_NIGHT[] = { L"its late. party anyway", L"shades at night, so what" };
static const wchar_t *JD_COMFORT[] = { L"you good? i got you", L"walk it off, legend" };
static const wchar_t *JD_TAG[] = { L"tag, youre it", L"got you" };
static const wchar_t *JD_CATCH[] = { L"caught!", L"too slow" };
static const wchar_t *JD_TAGEND[] = { L"gg", L"i let you win" };
static const wchar_t *JD_KNOCK[] = { L"watch it", L"yo my chain" };
static const wchar_t *JD_HUG[] = { L"bring it in", L"party hug" };
static const wchar_t *JD_HUGBACK[] = { L"ayy ok", L"love you too bro" };
static const wchar_t *JD_SHOT[] = { L"not the shirt!!", L"OW" };
static const wchar_t *JD_SCARED[] = { L"wrong kind of weapon party", L"put that down bro", L"hold on hold on" };
static const wchar_t *JD_MOURN[] = { L"nah. get up", L"party is over..." };
static const wchar_t *JD_REVIVE[] = { L"im back", L"did the shades make it?" };
static const wchar_t *JD_PATCH[] = { L"good as new", L"thanks doc" };

/* ============================================================ Seth: a very nerdy tactician; full sentences, plans, maps and statistics */
static const wchar_t *SE_IDLE[] = { L"Technically, standing still is a valid opening.", L"I have a contingency for the contingency.", L"Phase one: observe. Phase two: snacks.", L"Your taskbar is excellent high ground.", L"Statistically, someone falls over in the next minute.", L"I drew up a map of your desktop. It has a legend.", L"Um, actually, it's a tactical retreat, not running away.", L"The left monitor edge is badly defended.", L"I ran the numbers. Then I ran them again for fun.", L"Forty-one tabs? That's a supply line problem.", L"Never fight uphill. Or before breakfast.", L"If they flank us, we flank the flank.", L"My plan has twelve steps. We're on step two.", L"I color-coded the battle plan. By urgency AND by mood.", L"Hmm. The cursor favors its right side.", L"I've been told I overprepare. I had a rebuttal ready." };
static const wchar_t *SE_CLICK[] = { L"Yes? Report.", L"Direct contact. Bold opening.", L"You've given away your position.", L"I predicted that click. Roughly.", L"Mind the glasses. They're load-bearing." };
static const wchar_t *SE_DRAG[] = { L"Unscheduled redeployment!", L"This isn't on the map!", L"Fine. Airlift. I can work with an airlift.", L"Put me down on the high ground, please." };
static const wchar_t *SE_THROWN[] = { L"I DID NOT APPROVE THIS TRAJECTORY!", L"Parabolic! It's PARABOLIC!", L"Ignoring air resistance, this is TERRIBLE!", L"ABORT! ABORT!" };
static const wchar_t *SE_LAND[] = { L"Ow. Impact angle: suboptimal.", L"Casualties: my dignity.", L"...I forgot to carry the one.", L"Glasses intact. Mission continues." };
static const wchar_t *SE_GETUP[] = { L"Regrouping.", L"A setback, not a defeat.", L"Noted. Adding that to the plan.", L"Step one of any plan: stand up." };
static const wchar_t *SE_WAKE[] = { L"I wasn't asleep, I was simulating.", L"Who's on watch?! ...me. I was on watch.", L"Situation report. Quickly." };
static const wchar_t *SE_PET[] = { L"Morale is up eleven percent.", L"Oh. That's... a very effective tactic.", L"I have no counter to this.", L"Proceed. For research." };
static const wchar_t *SE_WAVE[] = { L"Greetings, ally!", L"Signal received. Signaling back.", L"Hello! That was the friendly wave, not the attack wave." };
static const wchar_t *SE_HI[] = { L"Seth, tactician. I brought charts.", L"Reinforcements have arrived. It's just me.", L"I surveyed the desktop. We can win this." };
static const wchar_t *SE_BYE[] = { L"Strategic withdrawal!", L"Falling back. Keep the charts.", L"Never outstay a won position. Goodbye!" };
static const wchar_t *SE_ZZZ[] = { L"zzz... pincer movement... zzz", L"zz... knight to f3... zz", L"zzz... hold the taskbar... zzz" };
static const wchar_t *SE_WINDOW[] = { L"High ground acquired.", L"Excellent sight lines up here.", L"This window is now a watchtower." };
static const wchar_t *SE_RIDE[] = { L"Mobile command post!", L"The terrain is moving. The TERRAIN is MOVING.", L"Fascinating. Siege tower physics." };
static const wchar_t *SE_STARE[] = { L"You're scouting me. I respect it.", L"A staring contest is a war of attrition.", L"Hovering. Classic intimidation. Not working. Much." };
static const wchar_t *SE_HOP[] = { L"Vertical advantage!", L"Clearing the obstacle!", L"Hup. Calculated." };
static const wchar_t *SE_MORNING[] = { L"Good morning. The briefing started nine minutes ago.", L"Dawn. The classic time for a surprise attack. Or cereal." };
static const wchar_t *SE_NIGHT[] = { L"It's late. A tired army makes typos.", L"Night operations? You should sleep. That's an order. A suggestion." };
static const wchar_t *SE_COMFORT[] = { L"Every great general falls off something once.", L"You're alright. I have a bandage chart.", L"Regroup with me. We'll plan the revenge." };
static const wchar_t *SE_TAG[] = { L"Tagged. As foreseen on page four.", L"Your flank was open!", L"Checkmate. Wait, wrong game. Tag!" };
static const wchar_t *SE_CATCH[] = { L"Intercepted!", L"I cut off your escape route!", L"Predictable pathing!" };
static const wchar_t *SE_TAGEND[] = { L"Good match. I'll send you my notes.", L"A decisive result. I kept statistics." };
static const wchar_t *SE_KNOCK[] = { L"Collision! Formation, people, FORMATION!", L"Friendly fire!", L"Watch your spacing!" };
static const wchar_t *SE_HUG[] = { L"Initiating alliance.", L"Closing the distance. In a nice way.", L"This strengthens the coalition." };
static const wchar_t *SE_HUGBACK[] = { L"Treaty accepted.", L"Oh! A counter-hug. Deploying.", L"Alliance confirmed." };
static const wchar_t *SE_SHOT[] = { L"A flaw... in my... plan...", L"I didn't... account for... that...", L"MEDIC! Preferably two!" };
static const wchar_t *SE_SCARED[] = { L"That's an escalation! That is an ESCALATION!", L"New plan! The plan is RUN!", L"I only prepared for FOAM weapons!", L"Cover! Where's the COVER?!" };
static const wchar_t *SE_MOURN[] = { L"No... they weren't supposed to be lost in this version...", L"Man down! I repeat, MAN DOWN!", L"I should have seen it coming. That's my whole job." };
static const wchar_t *SE_REVIVE[] = { L"Back in play. Extra life. Outstanding.", L"I'm up! What turn is it?", L"I'm revising the plan. Heavily." };
static const wchar_t *SE_PATCH[] = { L"Fully restored. Your technique is textbook.", L"Hit points: full. Thank you.", L"Logistics wins wars. So do bandages." };

/* ============================================================ Mace: Every Line Like This (With An Aside) */
static const wchar_t *MC_IDLE[] = { L"Clocks Ticking (Pun Intended)", L"Nice Desktop (I've Seen Better)", L"Standing Around (Professionally)", L"Hat Status: Tall (As Always)", L"The Can Has Legs (Don't Ask)", L"Dressed Up For Nothing (Again)", L"Time Flies (Mine Has A Hat)", L"Suit's Dry Clean Only (Please Be Careful)", L"I Would Tip My Hat (It's Glued)", L"Thinking Deeply (About Soda)", L"Your Wallpaper Is Fine (I Guess)", L"Very Red Today (Every Day)" };
static const wchar_t *MC_CLICK[] = { L"Yes? (Make It Quick)", L"You Rang (I Heard)", L"That's My Suit (Hands Off)", L"Click Received (Unfortunately)" };
static const wchar_t *MC_DRAG[] = { L"Going Up (Against My Will)", L"Watch The Hat (Seriously)", L"I Can Walk (I Have Legs)" };
static const wchar_t *MC_THROWN[] = { L"I'm Flying (Not On Purpose)", L"HOLD MY HAT (I CAN'T)", L"THE CAN (SAVE THE CAN)" };
static const wchar_t *MC_LAND[] = { L"Ow (That's It)", L"Nailed It (I Did Not)", L"Hat's Fine (I'm Not)" };
static const wchar_t *MC_GETUP[] = { L"Back On My Feet (Barely)", L"Dusting Off The Suit (Again)", L"Nobody Saw That (You Saw That)" };
static const wchar_t *MC_WAKE[] = { L"I'm Up (I'm Not)", L"Good Nap (Bad Timing)", L"What Time Is It (Ask The Clock)" };
static const wchar_t *MC_PET[] = { L"Acceptable (Keep Going)", L"Mind The Hat (But Continue)", L"I'm Smiling (On The Inside)" };
static const wchar_t *MC_WAVE[] = { L"Hello (Formally)", L"Greetings (With Style)" };
static const wchar_t *MC_HI[] = { L"Mace Is Here (Finally)", L"The Suit Has Arrived (With Me In It)" };
static const wchar_t *MC_BYE[] = { L"Time's Up (Pun Intended)", L"Leaving (In Style)", L"Hats Off (Mine Stays On)" };
static const wchar_t *MC_ZZZ[] = { L"Zzz (Zzz)", L"Sleeping (Do Not Disturb)" };
static const wchar_t *MC_WINDOW[] = { L"Great View (Nice Tabs)", L"Window Seat (Literally)" };
static const wchar_t *MC_RIDE[] = { L"First Class (No Drinks)", L"We're Moving (Why)" };
static const wchar_t *MC_STARE[] = { L"Staring Is Rude (I'm Flattered)", L"It's The Hat (I Know)" };
static const wchar_t *MC_HOP[] = { L"Hop (Gracefully)", L"Jumped (Hat Stayed On)" };
static const wchar_t *MC_MORNING[] = { L"Good Morning (Debatable)", L"Early (Too Early)" };
static const wchar_t *MC_NIGHT[] = { L"It's Late (Go To Sleep)", L"Past Midnight (Tick Tock)" };
static const wchar_t *MC_COMFORT[] = { L"You're Okay (Probably)", L"Rough Fall (I Gave It A Seven)" };
static const wchar_t *MC_TAG[] = { L"Tag (You're It)", L"Got You (Too Easy)" };
static const wchar_t *MC_CATCH[] = { L"Caught You (In A Suit)", L"Gotcha (Literally)" };
static const wchar_t *MC_TAGEND[] = { L"Good Game (I Won)", L"Game Over (My Shoes Hurt)" };
static const wchar_t *MC_KNOCK[] = { L"Excuse You (Rude)", L"Mind The Suit (It's Pressed)" };
static const wchar_t *MC_HUG[] = { L"Hug Time (Don't Wrinkle Me)", L"Come Here (Just Once)" };
static const wchar_t *MC_HUGBACK[] = { L"Fine (This Is Nice)", L"Hugging Back (Reluctantly)" };
static const wchar_t *MC_SHOT[] = { L"Shot (Not The Good Kind)", L"My Suit (And Also Me)" };
static const wchar_t *MC_SCARED[] = { L"That's A Gun (That's A Gun)", L"Leaving Now (Quickly)", L"Let's Talk (Please)" };
static const wchar_t *MC_MOURN[] = { L"They Were Good (Mostly)", L"Hat Off (This Once)" };
static const wchar_t *MC_REVIVE[] = { L"I'm Back (Miss Me)", L"Second Wind (Clock Reset)" };
static const wchar_t *MC_PATCH[] = { L"Good As New (Slightly Used)", L"Thank You (Sincerely)" };

/* ============================================================ Affection: the biggest Dr. Stone fan there is; "oki" */
static const wchar_t *AF_IDLE[] = { L"Dr. STONE better bro", L"Do you wanna watch Dr. Stone with me", L"Lalalalala", L"Do ya know what my favorite word is", L"I freaking love Entropy", L"Everything is a Dr. Stone ref if you try", L"Okai whale", L"Yes no maybee so", L"I miss Senku and I watched it this morning", L"Science is so cool heheheh", L"Uhm. Dr. Stone.", L"Wacka is so cool", L"I wonder what elenvz is doing", L"Ten billion percent sure I'm hungry", L"If we got turned to stone I'd count the seconds too", L"I should make soap. Like in Dr. Stone.", L"Rewatching season 1 again oki bye", L"Is that a rock?? Dr. STONE ref??" };
static const wchar_t *AF_CLICK[] = { L"Oki", L"Heheheh", L"Yes?", L"Oh. Okai.", L"Is this about Dr. Stone" };
static const wchar_t *AF_DRAG[] = { L"Uhm", L"Where are we going", L"Oki I guess we're flying", L"Put me by the TV Dr. Stone is on" };
static const wchar_t *AF_THROWN[] = { L"AHAHAHAHA", L"THIS IS NOT VERY SCIENCE", L"NOPE NOPE NOPE", L"SENKU HELP" };
static const wchar_t *AF_LAND[] = { L"Ow", L"I'm oki", L"Uhm. Ouch.", L"Gravity. Also science." };
static const wchar_t *AF_GETUP[] = { L"Oki I'm up", L"Still better than being stone", L"Heheheh again" };
static const wchar_t *AF_WAKE[] = { L"I was dreaming about Dr. Stone", L"Oh. Hi.", L"How many years was I asleep" };
static const wchar_t *AF_PET[] = { L"Heheheh", L"Oki this is nice", L"More pls", L"You may continue" };
static const wchar_t *AF_WAVE[] = { L"Hiii", L"Hi hi hi", L"Oki hi" };
static const wchar_t *AF_HI[] = { L"Hi do you like Dr. Stone", L"I'm here oki", L"Lalalala hi" };
static const wchar_t *AF_BYE[] = { L"Oki bye", L"Gonna go watch Dr. Stone", L"Byeee" };
static const wchar_t *AF_ZZZ[] = { L"zzz... senku... zzz", L"zz... one second... two seconds... zz", L"zzz... my dr. stone blanket... zzz" };
static const wchar_t *AF_WINDOW[] = { L"Is there Dr. Stone in this window", L"Oki good seat", L"You should open Dr. Stone here" };
static const wchar_t *AF_RIDE[] = { L"Weeee", L"Oki we're moving", L"Is this a Dr. Stone invention" };
static const wchar_t *AF_STARE[] = { L"What", L"Do I have a leaf on me", L"Want me to tell you about Dr. Stone" };
static const wchar_t *AF_HOP[] = { L"Hup", L"Boing heheheh", L"Oki jump" };
static const wchar_t *AF_MORNING[] = { L"Good morning have you watched Dr. Stone yet", L"Morning. Oki. Science time." };
static const wchar_t *AF_NIGHT[] = { L"Go to sleep oki", L"One more episode. Then sleep." };
static const wchar_t *AF_COMFORT[] = { L"Aw are you oki", L"You can borrow my Dr. Stone blanket", L"It's oki I'm here" };
static const wchar_t *AF_TAG[] = { L"Tag heheheh", L"You're it oki", L"Got ya" };
static const wchar_t *AF_CATCH[] = { L"Gotcha", L"AHAHAHA caught you", L"Come back here" };
static const wchar_t *AF_TAGEND[] = { L"Oki that was fun", L"I won right. Yes no maybee so" };
static const wchar_t *AF_KNOCK[] = { L"Uhm hello", L"Oh sorry", L"Larper", L"Bonk heheheh" };
static const wchar_t *AF_HUG[] = { L"Hug oki", L"Come here", L"Hug for you" };
static const wchar_t *AF_HUGBACK[] = { L"Yay", L"Oki hugging back", L"Heheheh" };
static const wchar_t *AF_SHOT[] = { L"Uhm ow", L"Not oki", L"Tell them... to watch... Dr. Stone..." };
static const wchar_t *AF_SCARED[] = { L"NOPE", L"NOT OKI NOT OKI", L"Uhm put that down", L"Senku would NOT approve" };
static const wchar_t *AF_MOURN[] = { L"Noooo", L"We need the revival fluid", L"They didn't even finish Dr. Stone" };
static const wchar_t *AF_REVIVE[] = { L"I got depetrified", L"Oki I'm back", L"REVIVAL FLUID WORKS" };
static const wchar_t *AF_PATCH[] = { L"Oki all better", L"Thank youuu", L"Science fixed me" };

/* ============================================================ Elena: lowercase, a rhythm game pro, always fishing */
static const wchar_t *EN_IDLE[] = { L"yo this desktop is hella aura", L"im gonna full combo everything today", L"append is so easy bro. it is not", L"one great. ONE GREAT.", L"im doing a challenge in fisch rn", L"bro just let me fish", L"my fingers are warmed up", L"i need a mythical rn", L"do you ever just fc a 32 and feel nothing", L"huss huss huss", L"wait wait", L"what if you turned into a mango and rolled around the garden", L"haha sometimes", L"im saving crystals i swear", L"just one more song", L"the fish are NOT biting", L"ap or nothing" };
static const wchar_t *EN_CLICK[] = { L"hi", L"?", L"yo", L"wait im mid song", L"bto what" };
static const wchar_t *EN_DRAG[] = { L"bro", L"where are we going", L"i was fishing", L"wait wait wait" };
static const wchar_t *EN_THROWN[] = { L"stOOOOOOOPPPPPP", L"BROOOOO", L"MY COMBO", L"WHAT THE" };
static const wchar_t *EN_LAND[] = { L"ow", L"there goes my combo", L"ok", L"that was a miss" };
static const wchar_t *EN_GETUP[] = { L"im good", L"ok retry", L"from the top" };
static const wchar_t *EN_WAKE[] = { L"what", L"did i lose my streak", L"ok im up" };
static const wchar_t *EN_PET[] = { L"omg", L"this is great", L"haha ok", L"yes bro" };
static const wchar_t *EN_WAVE[] = { L"hi guys", L"yo", L"hiii" };
static const wchar_t *EN_HI[] = { L"hi guys", L"yo clockwise is genuinely awesome", L"elena is here" };
static const wchar_t *EN_BYE[] = { L"ok bye", L"gonna go play pjsk", L"going fishing brb" };
static const wchar_t *EN_ZZZ[] = { L"zzz... perfect... perfect... great... NO", L"zz... nibble... zz", L"zzz... full combo... zzz" };
static const wchar_t *EN_WINDOW[] = { L"good fishing spot", L"nice view", L"can i play pjsk on this" };
static const wchar_t *EN_RIDE[] = { L"yooo", L"this is hella aura", L"boat" };
static const wchar_t *EN_STARE[] = { L"?", L"what", L"can i help you" };
static const wchar_t *EN_HOP[] = { L"flick note", L"hup", L"boing" };
static const wchar_t *EN_MORNING[] = { L"morning. daily songs time", L"its so early bro" };
static const wchar_t *EN_NIGHT[] = { L"one more song then sleep", L"night fish hit different" };
static const wchar_t *EN_COMFORT[] = { L"you good?", L"its ok bro", L"even i miss notes. sometimes" };
static const wchar_t *EN_TAG[] = { L"tag", L"perfect timing", L"you're it bro" };
static const wchar_t *EN_CATCH[] = { L"reeled you in", L"caught one", L"hooked" };
static const wchar_t *EN_TAGEND[] = { L"ez", L"all perfect" };
static const wchar_t *EN_KNOCK[] = { L"bro", L"?", L"watch it im on a combo" };
static const wchar_t *EN_HUG[] = { L"cmere", L"hug", L"hi hi" };
static const wchar_t *EN_HUGBACK[] = { L"aw", L"ok this is great", L"bet" };
static const wchar_t *EN_SHOT[] = { L"bro...", L"life bar... zero...", L"not like this" };
static const wchar_t *EN_SCARED[] = { L"WHAT", L"BRO PUT THAT DOWN", L"WHY DO YOU HAVE THAT", L"stOOOPPP" };
static const wchar_t *EN_MOURN[] = { L"NOOO", L"bro come back", L"they were hella aura" };
static const wchar_t *EN_REVIVE[] = { L"continue? yes", L"im back", L"used a crystal for that" };
static const wchar_t *EN_PATCH[] = { L"omg thank you", L"life restored", L"all good" };

/* ============================================================ Pac (called Pink in the code): bait trade offers and far too many emoji; acts tough, is not */
static const wchar_t *PK_IDLE[] = { L"I will give you 5 vbucks if you give me rizzy mango iPod 😂😂👌👌🥶🥶🥶", L"This desktop is lowkey bussin 😂👌", L"Who up scrolling they mango 🥭🥶", L"I have 5 vbucks and a dream 😂😂", L"Trade offer: I receive iPod, you receive nothing 👌", L"Rizzy mango iPod where are you 😭😭", L"My ears are NOT cute. They are SIGMA 😼", L"Don't look at me like that!! ...ok you can look 😳", L"+1000 aura for standing here 🥶🥶", L"I'm not a cat. Meow. FORGET I SAID THAT 😾", L"The bell stays ON 🔔👌", L"Is this wifi free range 😂😂", L"I could beat all of you up btw 😼👊", L"Mango flavored everything 🥭👌👌", L"My playlist is one song and it's 10 hours 🥶", L"Can I pay in vbucks 😂👌", L"I'm built different (cute) 🥶🥶", L"Bro thinks he's the cursor 😂😂😂", L"Someone said grass?? never heard of her 😭", L"I'll fight your taskbar rn 😼", L"No scam. Trust. 😂👌", L"That's crazy. Anyway iPod? 🥭", L"This outfit cost 5 vbucks 🥶👌", L"L + ratio + no mango 😂😂" };
static const wchar_t *PK_CLICK[] = { L"You rang?? 😼", L"That'll be 5 vbucks 👌", L"Do you have the iPod or not 🥭", L"Hands off the drip 🥶", L"W click 😂👌" };
static const wchar_t *PK_DRAG[] = { L"PUT ME DOWN!! 😾", L"This is NOT rizzy 😭😭", L"My bows!! 🎀", L"Uber driver is crazy 😂😂", L"Where are you taking me 🥶" };
static const wchar_t *PK_THROWN[] = { L"NOT THE MANGOOOO 😭😭😭", L"I'M GONNA SUE 😾😾", L"AIRDROP 😂😂🥶🥶", L"MEOOOOW 🙀" };
static const wchar_t *PK_LAND[] = { L"Ow!! -5 vbucks 😭", L"Cats always land on... ow 😿", L"I meant to do that 🥶👌", L"Default dance landing 😂" };
static const wchar_t *PK_GETUP[] = { L"You saw NOTHING 😾", L"Respawned 👌", L"We go again 🥶" };
static const wchar_t *PK_WAKE[] = { L"Who dares wake me 😾", L"I was dreaming of iPod 🥭😭", L"5 more minutes for 5 vbucks 👌" };
static const wchar_t *PK_PET[] = { L"I don't even like this!! ...don't stop 😳", L"Purrrr. THAT WAS THE BELL 🔔😾", L"W pets 😂👌👌", L"+1000 aura for you 🥶" };
static const wchar_t *PK_WAVE[] = { L"Hiii 😼👌", L"Yooo 🥶", L"Greetings, vbucks haver 😂" };
static const wchar_t *PK_HI[] = { L"Pac is here 🥶🥶🥶", L"The rizz has arrived 😂👌", L"Did someone order cute?? NOT ME 😾" };
static const wchar_t *PK_BYE[] = { L"Bye!! Keep the mango cold 🥭🥶", L"Logging off. Mail me the iPod 😂👌", L"I'm not gonna miss you!! ...maybe 😿" };
static const wchar_t *PK_ZZZ[] = { L"zzz... vbucks... 😴", L"zzz... mango... 🥭", L"mrrp... zzz 😴" };
static const wchar_t *PK_WINDOW[] = { L"Premium window. 5 vbucks to pass 👌", L"Penthouse arc 🥶🥶", L"This tab is so mango 🥭😂" };
static const wchar_t *PK_RIDE[] = { L"WEEEE 😂😂😂", L"Window drift is crazy 🥶", L"Faster!! 😼" };
static const wchar_t *PK_STARE[] = { L"Take a picture. 5 vbucks 👌", L"What are you looking at!! 😳", L"Staring contest?? I win 😼" };
static const wchar_t *PK_HOP[] = { L"Boing 😂👌", L"Cat jump 😼", L"Get jumped on 🥶" };
static const wchar_t *PK_MORNING[] = { L"Good morning gamers 🥶👌", L"Too early. Even the mango is asleep 🥭😴" };
static const wchar_t *PK_NIGHT[] = { L"3am challenge GONE WRONG 😂😂", L"Night time is cat time 😼" };
static const wchar_t *PK_COMFORT[] = { L"Don't cry!! Here's 5 vbucks 😿👌", L"I'm not worried!! ...are you ok 😳", L"Walk it off king 🥶" };
static const wchar_t *PK_TAG[] = { L"Tagged!! 😂👌", L"You're it L bozo 😼", L"Too slow 🥶🥶" };
static const wchar_t *PK_CATCH[] = { L"Gotcha 😼👌", L"Caught in 4K 😂😂" };
static const wchar_t *PK_TAGEND[] = { L"GG ez 😂👌", L"I let you win!! 😾" };
static const wchar_t *PK_KNOCK[] = { L"HEY!! Watch the ears 😾", L"Bumped me for WHAT 😭", L"That's 5 vbucks in damages 👌" };
static const wchar_t *PK_HUG[] = { L"It's not a hug it's a trap 😳", L"Cmere!! Don't make it weird 😾", L"Free hug (5 vbucks) 👌" };
static const wchar_t *PK_HUGBACK[] = { L"H-hey!! ...ok 😳", L"W hug 🥶👌", L"You're warm. NOT THAT I CARE 😾" };
static const wchar_t *PK_SHOT[] = { L"I'm lagging 😭😭", L"Tell iPod... I loved him 🥭", L"Not rizzy... 💀" };
static const wchar_t *PK_SCARED[] = { L"AYO PUT THAT DOWN 😭😭", L"I'LL GIVE YOU ALL 5 VBUCKS 😭👌", L"BAD!! BAD HUMAN 🙀" };
static const wchar_t *PK_MOURN[] = { L"NOOO THEY OWED ME VBUCKS 😭😭😭", L"Get up!! This isn't funny 😿", L"F in the chat 💀" };
static const wchar_t *PK_REVIVE[] = { L"I had 8 more lives 😼👌", L"I'm so back 🥶🥶🥶", L"Never doubt the mango 🥭" };
static const wchar_t *PK_PATCH[] = { L"Thanks... don't tell anyone 😳", L"W healer 😂👌", L"Good as new 🥶" };

/* ============================================================ Plum Gubby: confused, sweary, always a bit about to explode */
static const wchar_t *PG_IDLE[] = { L"yo wsp its me plum gooby uhh i fucking dunno what fucking shit imma say", L"im focking exploding what the fock", L"yo wsp", L"uhh", L"what the fock is a taskbar", L"i forgor what i was fucking doing", L"im so fucking purple bro", L"these wings dont do shit", L"bro i got four fucking legs", L"who put this fucking carpet here", L"im a gubby. a plum one. thats it thats the whole shit", L"i ate a plum once. felt fucking weird about it", L"yo is it hot in here or am i focking exploding again", L"nah what the fock is this window", L"im just standing here bro what the fock", L"my ears are so fucking big i hear everything", L"dont look at my mouth it just does that shit", L"imma say something. nah i forgot that shit", L"plum gooby reporting for uhh fucking nothing", L"bro my ass is so fuzzy" };
static const wchar_t *PG_CLICK[] = { L"what the fock", L"yo wsp", L"stop poking my shit", L"uhh hello??", L"bro" };
static const wchar_t *PG_DRAG[] = { L"YO WHAT THE FOCK", L"put me the fuck down", L"my legs bro my LEGS", L"where the fock are we going" };
static const wchar_t *PG_THROWN[] = { L"WHAT THE FOOOOCK", L"OH SHIIIIT", L"IM FOCKING FLYING", L"WHY DID YOU DO THAT SHIIIT" };
static const wchar_t *PG_LAND[] = { L"ow shit", L"my fucking ass", L"that focking hurt", L"i landed on like two legs" };
static const wchar_t *PG_GETUP[] = { L"aight what the fock", L"im good im fucking good", L"ok shit" };
static const wchar_t *PG_WAKE[] = { L"huh what the fock", L"who the fuck woke me up", L"i was having a plum dream bro" };
static const wchar_t *PG_PET[] = { L"ohh shit thats nice", L"yo dont fucking stop", L"im so focking fluffy", L"hell yeah" };
static const wchar_t *PG_WAVE[] = { L"yo wsp", L"wsp motherfocker", L"heyy uhh hi" };
static const wchar_t *PG_HI[] = { L"yo wsp its me plum gooby", L"plum gooby in this bitch", L"uhh where the fock am i" };
static const wchar_t *PG_BYE[] = { L"aight im out this bitch", L"peace the fock out", L"bye or some shit" };
static const wchar_t *PG_ZZZ[] = { L"zzz... fock... zzz", L"zzz... plums... shit...", L"zzz... exploding... zzz" };
static const wchar_t *PG_WINDOW[] = { L"yo i can see all your shit from here", L"nice fucking view", L"this window is mid as shit" };
static const wchar_t *PG_RIDE[] = { L"WHY IS THE FLOOR FOCKING MOVING", L"yo this shit is fast", L"hell yeahhh" };
static const wchar_t *PG_STARE[] = { L"the fock you looking at", L"what. what. WHAT", L"is there shit on my face" };
static const wchar_t *PG_HOP[] = { L"oh shit", L"boing motherfocker", L"hup" };
static const wchar_t *PG_MORNING[] = { L"its too fucking early for this shit", L"morning or whatever the fock" };
static const wchar_t *PG_NIGHT[] = { L"go the fuck to sleep bro", L"its so focking late" };
static const wchar_t *PG_COMFORT[] = { L"yo you good bro", L"that looked like it fucking hurt", L"aight shit happens" };
static const wchar_t *PG_TAG[] = { L"tag bitch", L"youre it motherfocker" };
static const wchar_t *PG_CATCH[] = { L"got your ass", L"caught that shit" };
static const wchar_t *PG_TAGEND[] = { L"im fucking tired", L"four legs and i still focking lost" };
static const wchar_t *PG_KNOCK[] = { L"YO WATCH IT", L"what the fock bro", L"my fucking wing" };
static const wchar_t *PG_HUG[] = { L"cmere you focker", L"bring it in bro" };
static const wchar_t *PG_HUGBACK[] = { L"aw shit bro", L"ok this is fucking nice" };
static const wchar_t *PG_SHOT[] = { L"what the fock...", L"aw shit... im exploding... for real...", L"not the fucking fur" };
static const wchar_t *PG_SCARED[] = { L"OH FOCK OH SHIT", L"BRO PUT THAT SHIT DOWN", L"WHAT THE FOCK IS THAT" };
static const wchar_t *PG_MOURN[] = { L"NOOO WHAT THE FOCK", L"get the fuck up bro please", L"nah this shit aint funny" };
static const wchar_t *PG_REVIVE[] = { L"im fucking back", L"what the fock happened", L"death was mid as shit" };
static const wchar_t *PG_PATCH[] = { L"thanks motherfocker", L"hell yeah im fixed", L"ok that focking helped" };

/* ============================================================ Sebita: a gentleman, until he relaxes and talks like the internet */
static const wchar_t *SB_IDLE[] = { L"Hello gentleman", L"This is as Golden as Gold. It's peak.", L"You are not a cat bro", L"My monocle is on fleek, as they say.", L"WATCH OUT HE HAS A GUN. MARIO PLEEEASE DONT KILL ME MARIO PLEEEASE", L"A fine evening for standing about.", L"Whom? It's an owl joke.", L"bro this desktop is lowkey elegant", L"I am an owl. Or something near it.", L"The hat stays on. Always.", L"nah that window is wild", L"I do say, that cursor is rather quick.", L"peak. Simply peak.", L"One must polish one's monocle twice daily.", L"bro really has 30 tabs open", L"Golden. Absolutely golden.", L"I possess no knees and I am at peace with it.", L"wait that's actually kinda fire", L"Good sir, where is the snack drawer?", L"MARIO I HAVE A FAMILY" };
static const wchar_t *SB_CLICK[] = { L"Hello gentleman", L"Yes, good sir?", L"bro what", L"Mind the feathers." };
static const wchar_t *SB_DRAG[] = { L"Unhand me, good sir!", L"bro where are we going", L"My hat! Mind my hat!", L"This is most ungentlemanly." };
static const wchar_t *SB_THROWN[] = { L"MARIO PLEEEEASE", L"MY MONOCLEEEE", L"I CAN'T ACTUALLY FLY BROOO", L"GOOD HEAVENS" };
static const wchar_t *SB_LAND[] = { L"Oh that must hurt bro. It did.", L"My dignity...", L"ow bro", L"A soft landing it was not." };
static const wchar_t *SB_GETUP[] = { L"Composure restored.", L"ok we're good", L"The hat survived. Peak." };
static const wchar_t *SB_WAKE[] = { L"Hoo goes there?", L"bro I was sleeping", L"Is it tea time?" };
static const wchar_t *SB_PET[] = { L"Golden, good sir. Golden.", L"ok that's peak", L"A gentleman does not purr. Hoo.", L"bro don't stop" };
static const wchar_t *SB_WAVE[] = { L"Hello gentleman", L"Good day!", L"yo" };
static const wchar_t *SB_HI[] = { L"Hello gentleman. Sebita has arrived.", L"Good evening, all.", L"It's peak to be here." };
static const wchar_t *SB_BYE[] = { L"Farewell, gentleman.", L"I tip my hat to you.", L"aight I'm out bro" };
static const wchar_t *SB_ZZZ[] = { L"zzz... golden...", L"hoo... zzz...", L"zzz... mario please..." };
static const wchar_t *SB_WINDOW[] = { L"A splendid balcony.", L"bro the view is peak", L"I shall take this one." };
static const wchar_t *SB_RIDE[] = { L"Driver, onward!", L"yo this is kinda fire", L"Slow down good sir!" };
static const wchar_t *SB_STARE[] = { L"Do I have something on my beak?", L"bro stop staring", L"I also do not blink much." };
static const wchar_t *SB_HOP[] = { L"Hup!", L"A most dignified hop.", L"boing bro" };
static const wchar_t *SB_MORNING[] = { L"Good morning gentleman.", L"An owl awake at dawn. Tragic." };
static const wchar_t *SB_NIGHT[] = { L"Ah, my hours.", L"Night time is peak time bro" };
static const wchar_t *SB_COMFORT[] = { L"Oh that must hurt bro", L"There, there, good sir.", L"you good bro?" };
static const wchar_t *SB_TAG[] = { L"You are it, good sir.", L"tag bro" };
static const wchar_t *SB_CATCH[] = { L"Caught, gentleman.", L"got you bro" };
static const wchar_t *SB_TAGEND[] = { L"A golden game.", L"bro I'm so out of breath" };
static const wchar_t *SB_KNOCK[] = { L"Pardon YOU.", L"bro watch it", L"My monocle!" };
static const wchar_t *SB_HUG[] = { L"Come here, good sir.", L"bring it in bro" };
static const wchar_t *SB_HUGBACK[] = { L"How golden.", L"aw bro" };
static const wchar_t *SB_SHOT[] = { L"mario... why...", L"Tell them... it was peak...", L"Not the hat..." };
static const wchar_t *SB_SCARED[] = { L"WATCH OUT HE HAS A GUN", L"MARIO PLEEEASE DONT KILL ME", L"GOOD SIR PUT THAT DOWN" };
static const wchar_t *SB_MOURN[] = { L"NO!! They were golden!", L"bro get up please", L"I remove my hat. Briefly." };
static const wchar_t *SB_REVIVE[] = { L"As good as gold.", L"bro I saw the light", L"I have returned, gentleman." };
static const wchar_t *SB_PATCH[] = { L"Much obliged, good sir.", L"you're a real one bro", L"Golden work." };

/* ============================================================ Does Bad Things Guy: quiet, polite and deeply unsettling */
static const wchar_t *BT_IDLE[] = { L"my mind my face its all yours at the end of the day", L"ill watch as you bleed", L"i do bad things", L"the saw is part of me now", L"its all smiles down here", L"i havent blinked in a while. have you", L"every door is a little bit open", L"you left the light on for me. how kind", L"im always grinning. it doesnt come off", L"listen. it hums when youre near", L"i like it when its quiet. then i like it when its not", L"ask me what i do. go on", L"at the end of the day its only me and you", L"i know which floorboard creaks", L"dont mind the noise. thats just my hand", L"some things are bad. i do those", L"you have such a nice desktop. hold still", L"the night has teeth. so do i" };
static const wchar_t *BT_CLICK[] = { L"yes. come closer", L"careful. its sharp", L"you touched the bad hand", L"hello again" };
static const wchar_t *BT_DRAG[] = { L"take me wherever you like", L"im all yours", L"oh. are we leaving", L"dont look at the saw" };
static const wchar_t *BT_THROWN[] = { L"HAHAHAHA", L"YES. AGAIN", L"WATCH ME FALL", L"ITS ALL YOURSSS" };
static const wchar_t *BT_LAND[] = { L"that was a bad thing", L"i felt that. good", L"still smiling" };
static const wchar_t *BT_GETUP[] = { L"you cant keep it down", L"up again. always", L"where were we" };
static const wchar_t *BT_WAKE[] = { L"i wasnt sleeping", L"i was watching the whole time", L"is it time" };
static const wchar_t *BT_PET[] = { L"gentle. thats new", L"nobody does that", L"careful of the teeth" };
static const wchar_t *BT_WAVE[] = { L"hello there", L"i see you", L"come say hello" };
static const wchar_t *BT_HI[] = { L"i do bad things", L"did you miss my face", L"im here now. all of me" };
static const wchar_t *BT_BYE[] = { L"ill be under the window", L"keep the light on", L"at the end of the day i come back" };
static const wchar_t *BT_ZZZ[] = { L"...my eyes are open...", L"hm hm hm... whirr...", L"...all yours..." };
static const wchar_t *BT_WINDOW[] = { L"i can see everyone from here", L"such thin glass", L"someone left this open" };
static const wchar_t *BT_RIDE[] = { L"faster", L"where are you taking me. good", L"the walls are moving" };
static const wchar_t *BT_STARE[] = { L"ill win this one", L"dont blink", L"yes. look" };
static const wchar_t *BT_HOP[] = { L"up i go", L"whirr", L"hee" };
static const wchar_t *BT_MORNING[] = { L"the sun again. shame", L"you made it to morning" };
static const wchar_t *BT_NIGHT[] = { L"now its my time", L"the good hours. for bad things" };
static const wchar_t *BT_COMFORT[] = { L"does it hurt. tell me about it", L"there there. smile", L"ill sit with you" };
static const wchar_t *BT_TAG[] = { L"found you", L"run", L"its you now" };
static const wchar_t *BT_CATCH[] = { L"got you. all of you", L"nowhere left" };
static const wchar_t *BT_TAGEND[] = { L"we can stop. for now", L"that was fun. it was bad" };
static const wchar_t *BT_KNOCK[] = { L"do it again", L"you bumped the bad hand", L"hee hee" };
static const wchar_t *BT_HUG[] = { L"come here. mind the saw", L"all yours" };
static const wchar_t *BT_HUGBACK[] = { L"oh. thats warm", L"nobody holds the saw side" };
static const wchar_t *BT_SHOT[] = { L"heh... good one...", L"now thats... a bad thing...", L"still... smiling..." };
static const wchar_t *BT_SCARED[] = { L"oh i like that", L"you do bad things too", L"point it at me then" };
static const wchar_t *BT_MOURN[] = { L"thats my job", L"get up. it isnt funny without you", L"oh. thats a real bad thing" };
static const wchar_t *BT_REVIVE[] = { L"you knew id be back", L"did you miss my face", L"that didnt take" };
static const wchar_t *BT_PATCH[] = { L"you fixed the bad guy", L"thats a good thing. strange", L"the stitches match my smile" };

/* ============================================================ Coconut: short plain sentences. Tuff. */
static const wchar_t *CO_IDLE[] = { L"I am tuff coconut", L"Coconut instead of a head", L"I like coconuts", L"Hello", L"I am in a suit. I am tuff.", L"There is water in my head", L"I have a meeting. It is about coconuts.", L"This is my head. It is a coconut.", L"I do not have a face. I am ok.", L"I am very tuff today", L"Do you like coconuts. I like coconuts.", L"My tie is olive. That is not a coconut.", L"Hello again", L"I have three holes. That is normal.", L"I fell from a tree. Then I got a job.", L"Tuff coconut is thinking", L"If you knock on me it goes tok", L"One coconut. That is me." };
static const wchar_t *CO_CLICK[] = { L"Hello", L"Tok tok", L"I am tuff", L"That is my head" };
static const wchar_t *CO_DRAG[] = { L"I am being carried", L"Coconuts do this in the sea", L"I am still tuff", L"Hello, where" };
static const wchar_t *CO_THROWN[] = { L"COCONUT", L"I AM FALLING FROM THE TREE", L"HELLO", L"TUFF COCONUT GOES" };
static const wchar_t *CO_LAND[] = { L"Tok", L"I did not crack", L"That is how coconuts land", L"I am tuff" };
static const wchar_t *CO_GETUP[] = { L"I am up. I am coconut.", L"Suit is ok. Head is ok.", L"Still tuff" };
static const wchar_t *CO_WAKE[] = { L"Hello", L"I was a sleeping coconut", L"Is it the meeting" };
static const wchar_t *CO_PET[] = { L"You are petting a coconut", L"I like this", L"Hello, hand", L"I am tuff but this is nice" };
static const wchar_t *CO_WAVE[] = { L"Hello", L"Peace. Coconut.", L"Hello, I am coconut" };
static const wchar_t *CO_HI[] = { L"Hello, I am tuff coconut", L"Coconut is here", L"Hello" };
static const wchar_t *CO_BYE[] = { L"Goodbye from coconut", L"I am rolling away", L"Bye, I am still tuff" };
static const wchar_t *CO_ZZZ[] = { L"zzz... coconut...", L"zzz... tuff...", L"zzz... hello..." };
static const wchar_t *CO_WINDOW[] = { L"It is high here. Like a tree.", L"I am a coconut on a window", L"Good office" };
static const wchar_t *CO_RIDE[] = { L"I am a fast coconut", L"I am floating to an island", L"Hello, wind" };
static const wchar_t *CO_STARE[] = { L"You are looking at a coconut", L"I have no eyes. I have three holes.", L"Hello" };
static const wchar_t *CO_HOP[] = { L"Hop. Coconut.", L"Tok", L"Tuff hop" };
static const wchar_t *CO_MORNING[] = { L"Good morning. I am coconut.", L"I had coconut for breakfast. It was a friend." };
static const wchar_t *CO_NIGHT[] = { L"Good night. I am coconut.", L"The moon is a white coconut" };
static const wchar_t *CO_COMFORT[] = { L"Do not crack", L"You are tuff too", L"Here is a coconut" };
static const wchar_t *CO_TAG[] = { L"You are coconut now", L"Tag. Tuff." };
static const wchar_t *CO_CATCH[] = { L"I caught you with my hands", L"Coconut wins" };
static const wchar_t *CO_TAGEND[] = { L"Good game. I like coconuts.", L"My water is shaking" };
static const wchar_t *CO_KNOCK[] = { L"Tok", L"That was my head", L"I am tuff. It is ok." };
static const wchar_t *CO_HUG[] = { L"Coconut hug", L"Hello, hug" };
static const wchar_t *CO_HUGBACK[] = { L"This is a good hug", L"I am a soft coconut" };
static const wchar_t *CO_SHOT[] = { L"I have cracked...", L"My water...", L"Tell them I was tuff..." };
static const wchar_t *CO_SCARED[] = { L"PLEASE I AM A COCONUT", L"DO NOT CRACK ME", L"HELLO?? HELLO" };
static const wchar_t *CO_MOURN[] = { L"You were tuff", L"Please get up. Hello?", L"I am a sad coconut" };
static const wchar_t *CO_REVIVE[] = { L"Coconut again", L"I grew back", L"Hello, I am tuff again" };
static const wchar_t *CO_PATCH[] = { L"Now I do not leak", L"Thank you. Coconut.", L"You glued me" };

/* ============================================================ anymousxe (AIDEN in the code): a mouse, mostly joking, always telling someone to lock in */
static const wchar_t *AI_IDLE[] = { L"wait what", L"bro is NOT locking in 😭", L"idrk", L"this is lowkey peak", L"im literally a mouse bro", L"gng im joking", L"who let bro cook", L"thats the joke bro", L"i forgot what i was doing", L"nah thats crazy 😂✌️", L"someone get bro some help", L"cheese run anyone", L"cant be real rn", L"lock in chat", L"im him. im the mouse", L"whos got the aux", L"bro this desktop is wild", L"ok but why", L"yo theres a cursor behind you", L"i got big plans today. sleeping" };
static const wchar_t *AI_CLICK[] = { L"what", L"wsp", L"bro", L"oh" };
static const wchar_t *AI_DRAG[] = { L"BRO", L"where we going gng", L"not the ears 😭", L"put me down lil bro" };
static const wchar_t *AI_THROWN[] = { L"BROOOO 😭😭", L"WHAT DID I DO", L"MOUSE DOWN", L"YO CHILL" };
static const wchar_t *AI_LAND[] = { L"ow bro", L"that was personal 😭", L"im good. im not good" };
static const wchar_t *AI_GETUP[] = { L"ok locked in", L"we good", L"dont clip that" };
static const wchar_t *AI_WAKE[] = { L"huh", L"i was NOT asleep", L"who called me" };
static const wchar_t *AI_PET[] = { L"oh ok", L"lowkey nice", L"squeak. dont tell anyone" };
static const wchar_t *AI_WAVE[] = { L"yo", L"wsp gng", L"hiii ✌️" };
static const wchar_t *AI_HI[] = { L"wsp chat", L"the mouse has arrived", L"im here whats up" };
static const wchar_t *AI_BYE[] = { L"aight im out ✌️", L"gtg", L"back to the mouse hole" };
static const wchar_t *AI_ZZZ[] = { L"zzz... cheese...", L"zzz... lock in...", L"zz... squeak" };
static const wchar_t *AI_WINDOW[] = { L"lowkey a good spot", L"i can see the kitchen from here", L"mouse on the house" };
static const wchar_t *AI_RIDE[] = { L"YOOO", L"this is so peak", L"who gave bro a license" };
static const wchar_t *AI_STARE[] = { L"what bro", L"is it the ears", L"you good?" };
static const wchar_t *AI_HOP[] = { L"hop", L"boing gng", L"light work" };
static const wchar_t *AI_MORNING[] = { L"its too early bro 😭", L"morning chat" };
static const wchar_t *AI_NIGHT[] = { L"why are we awake", L"mouse hours fr" };
static const wchar_t *AI_COMFORT[] = { L"you good gng?", L"nah that looked rough 😭", L"shake it off bro" };
static const wchar_t *AI_TAG[] = { L"tag ur it", L"gotcha bro", L"run gng" };
static const wchar_t *AI_CATCH[] = { L"caught lil bro", L"too ez ✌️" };
static const wchar_t *AI_TAGEND[] = { L"ggs", L"im cooked bro" };
static const wchar_t *AI_KNOCK[] = { L"bro??", L"watch the ears gng", L"what was that for 😭" };
static const wchar_t *AI_HUG[] = { L"bring it in gng", L"hug or whatever" };
static const wchar_t *AI_HUGBACK[] = { L"aw bro", L"ok this is peak" };
static const wchar_t *AI_SHOT[] = { L"bro... why...", L"tell the cheese i love it 😭", L"im cooked fr" };
static const wchar_t *AI_SCARED[] = { L"YO PUT THAT DOWN", L"GNG IM JUST A MOUSE 😭😭", L"WAIT WAIT WAIT" };
static const wchar_t *AI_MOURN[] = { L"NAH GET UP BRO 😭", L"this isnt funny gng", L"f in chat" };
static const wchar_t *AI_REVIVE[] = { L"im so back", L"light work", L"wait i died??" };
static const wchar_t *AI_PATCH[] = { L"ty gng", L"W bro ✌️", L"locked in again" };

/* ============================================================ Cryogen: a very cold snow leopard, gives final verdicts, threatens bans, takes it back */
static const wchar_t *CG_IDLE[] = { L"Meow =3", L"my final verdict is yes", L"boom", L"this desktop is kinda tuff but eh", L"I'm not even cold", L"Ok buddy", L"that sounds kinda distorted", L"you're doing EVERYTHING atp", L"honestly? was too complex", L"I'm joking. unless", L"Frutiger Aero desktop when", L"does anyone else hear a fan", L"actually I'm boutta take a nap", L"cough cough", L"oh god you'd have to replicate everything", L"2016 was a good year for blocks", L"I could freeze that. just saying", L"that's kinda simplified", L"the ears are load bearing", L"Hi guys" };
static const wchar_t *CG_CLICK[] = { L"Yeah", L"ahem", L"Yes?", L"Meow?" };
static const wchar_t *CG_DRAG[] = { L"put me down or you're banned", L"where are we going big boi", L"NOT by the ears", L"Ok buddy" };
static const wchar_t *CG_THROWN[] = { L"OH GOD", L"YOU'RE BANNED", L"aren't YOU the one who should be thrown", L"MEOWWW" };
static const wchar_t *CG_LAND[] = { L"boom", L"ow. cold floor", L"my final verdict: ow" };
static const wchar_t *CG_GETUP[] = { L"I'm good", L"always on my feet =3", L"we don't talk about that" };
static const wchar_t *CG_WAKE[] = { L"huh", L"ahem. I was awake", L"Hi guys" };
static const wchar_t *CG_PET[] = { L"Meow =3", L"purr. I'm joking. unless", L"ok that's kinda tuff" };
static const wchar_t *CG_WAVE[] = { L"Hi guys", L"Hi =3", L"Yo" };
static const wchar_t *CG_HI[] = { L"Hi guys", L"ahem. I have arrived", L"it got colder in here, that's me" };
static const wchar_t *CG_BYE[] = { L"ok bye guys", L"off to the freezer =3", L"I'm out" };
static const wchar_t *CG_ZZZ[] = { L"zzz... meow...", L"zzz... minus 196...", L"zz... final verdict..." };
static const wchar_t *CG_WINDOW[] = { L"nice window. 2016 vibes", L"this one's mine now", L"cat on a ledge =3" };
static const wchar_t *CG_RIDE[] = { L"you're moving EVERYTHING atp", L"weee =3", L"who's driving this" };
static const wchar_t *CG_STARE[] = { L"what", L"is it the hair", L"you can't see my eyes either" };
static const wchar_t *CG_HOP[] = { L"boing =3", L"boom", L"hop" };
static const wchar_t *CG_MORNING[] = { L"it's morning??? already", L"good morning guys" };
static const wchar_t *CG_NIGHT[] = { L"why are we up at 3 AM", L"night is when the cats run" };
static const wchar_t *CG_COMFORT[] = { L"you good?", L"I got ice for that", L"that looked cold. and I'd know" };
static const wchar_t *CG_TAG[] = { L"tag. you're frozen", L"got you =3", L"run big boi" };
static const wchar_t *CG_CATCH[] = { L"caught. final verdict", L"too slow buddy" };
static const wchar_t *CG_TAGEND[] = { L"ok I'm done", L"good game guys" };
static const wchar_t *CG_KNOCK[] = { L"excuse me???", L"watch it buddy", L"ow. banned" };
static const wchar_t *CG_HUG[] = { L"hug. I'm cold though", L"come here =3" };
static const wchar_t *CG_HUGBACK[] = { L"oh. warm", L"ok this is nice actually" };
static const wchar_t *CG_SHOT[] = { L"you're so banned", L"tell them... meow", L"oh god" };
static const wchar_t *CG_SCARED[] = { L"WAIT WAIT I'M JOKING", L"PUT IT DOWN OR YOU'RE BANNED", L"OH GOD" };
static const wchar_t *CG_MOURN[] = { L"get up big boi", L"this isn't funny", L"...I can keep them on ice" };
static const wchar_t *CG_REVIVE[] = { L"boom. I'm back", L"defrosted =3", L"eight lives left" };
static const wchar_t *CG_PATCH[] = { L"thanks buddy", L"good as new =3", L"Yeah that's better" };

/* ============================================================ Elite Octagon: a hovering purple fortress that wants to ship its own OS */
static const wchar_t *OC_IDLE[] = { L"hi", L"octagonos real release never or when i get claude code trust", L"i can install macos on a vm", L"android is cool because it runs on pc", L"eight sides btw", L"octagonos beta 0.0.1 is just the logo", L"i have like 30 cannons and i use none of them", L"vm inside a vm inside a vm", L"i am technically a boat", L"does this pc have virtualization on", L"octagonos will have eight taskbars", L"i dont have legs i have hover", L"booting android on a toaster next", L"circles are just octagons who gave up", L"my kernel panicked but i didnt", L"hi again" };
static const wchar_t *OC_CLICK[] = { L"hi", L"what", L"that was a turret" };
static const wchar_t *OC_DRAG[] = { L"wrong way", L"i have engines you know", L"towing the octagon" };
static const wchar_t *OC_THROWN[] = { L"ABANDON SHIP", L"OCTAGON DOWN", L"i did not install wings" };
static const wchar_t *OC_LAND[] = { L"thud", L"one side dented. seven left", L"crash dump saved" };
static const wchar_t *OC_GETUP[] = { L"rebooting", L"hovering again" };
static const wchar_t *OC_WAKE[] = { L"resumed from sleep", L"hi" };
static const wchar_t *OC_PET[] = { L"dont touch the cannons", L"ok thats nice", L"hi :)" };
static const wchar_t *OC_WAVE[] = { L"hi", L"hi (in octagon)" };
static const wchar_t *OC_HI[] = { L"hi", L"elite octagon online" };
static const wchar_t *OC_BYE[] = { L"shutting down", L"bye" };
static const wchar_t *OC_ZZZ[] = { L"zzz... compiling...", L"zzz... vm paused..." };
static const wchar_t *OC_WINDOW[] = { L"docked", L"i could install an os on this window", L"good parking spot" };
static const wchar_t *OC_RIDE[] = { L"moving platform", L"this is just like a vm migration" };
static const wchar_t *OC_STARE[] = { L"what", L"yes i am an octagon" };
static const wchar_t *OC_HOP[] = { L"boost", L"hop (no legs)" };
static const wchar_t *OC_MORNING[] = { L"morning update installed", L"hi good morning" };
static const wchar_t *OC_NIGHT[] = { L"night mode", L"still compiling octagonos" };
static const wchar_t *OC_COMFORT[] = { L"you ok", L"have you tried rebooting" };
static const wchar_t *OC_TAG[] = { L"target locked", L"tagged" };
static const wchar_t *OC_CATCH[] = { L"caught you with zero legs" };
static const wchar_t *OC_TAGEND[] = { L"ceasefire", L"gg" };
static const wchar_t *OC_KNOCK[] = { L"hull breach", L"hey" };
static const wchar_t *OC_HUG[] = { L"docking", L"hug. mind the turrets" };
static const wchar_t *OC_HUGBACK[] = { L"docked", L"aw" };
static const wchar_t *OC_SHOT[] = { L"they shot the octagon", L"blue screen..." };
static const wchar_t *OC_SCARED[] = { L"SHIELDS UP", L"I DONT HAVE SHIELDS" };
static const wchar_t *OC_MOURN[] = { L"reboot them", L"no backup??" };
static const wchar_t *OC_REVIVE[] = { L"restored from snapshot", L"hi im back" };
static const wchar_t *OC_PATCH[] = { L"patched", L"update complete" };

/* ============================================================ The Normal Guy: normal btw */
static const wchar_t *NG_IDLE[] = { L"im a wikipedia editor btw", L"if you use bogo sort for no reason on a 13-1000 element sorting you know what happens", L"i use windows 11 btw", L"i use soundcore Q20i headphones btw", L"if you are in Portugal and watch a tv channel WATCH RTP1 ITS GOOD", L"An ice core is a core sample that is typically removed from an ice sheet or a high mountain glacier.", L"im normal btw", L"[citation needed]", L"this desktop is a stub. you can help by expanding it", L"i have 2 arms and 2 legs. normal", L"i reverted 3 edits today btw", L"sorting algorithms are cool btw", L"i read the talk page. it was bad", L"my nose is an L btw", L"A circle is a shape consisting of all points at a given distance from a centre." };
static const wchar_t *NG_CLICK[] = { L"hi", L"yes?", L"normal click btw" };
static const wchar_t *NG_DRAG[] = { L"this is not normal", L"where are we going", L"please cite where we are going" };
static const wchar_t *NG_THROWN[] = { L"THIS IS NOT NORMAL", L"AAAA btw", L"REVERT THIS EDIT" };
static const wchar_t *NG_LAND[] = { L"ow btw", L"A fall is when you go down." };
static const wchar_t *NG_GETUP[] = { L"im normal again", L"fixed" };
static const wchar_t *NG_WAKE[] = { L"i was asleep btw", L"good. awake" };
static const wchar_t *NG_PET[] = { L"thats nice btw", L"a normal amount of pats" };
static const wchar_t *NG_WAVE[] = { L"hi", L"hello btw" };
static const wchar_t *NG_HI[] = { L"hi im the normal guy", L"im here btw" };
static const wchar_t *NG_BYE[] = { L"bye btw", L"i have to go edit wikipedia" };
static const wchar_t *NG_ZZZ[] = { L"zzz... btw...", L"zzz... ice core..." };
static const wchar_t *NG_WINDOW[] = { L"im on a window btw", L"A window is an opening in a wall." };
static const wchar_t *NG_RIDE[] = { L"the window is moving btw", L"this is normal" };
static const wchar_t *NG_STARE[] = { L"what", L"am i not normal" };
static const wchar_t *NG_HOP[] = { L"hop btw", L"normal jump" };
static const wchar_t *NG_MORNING[] = { L"good morning btw", L"RTP1 has the news on" };
static const wchar_t *NG_NIGHT[] = { L"its night btw", L"one more edit then sleep" };
static const wchar_t *NG_COMFORT[] = { L"are you ok", L"that was not normal" };
static const wchar_t *NG_TAG[] = { L"youre it btw", L"tag" };
static const wchar_t *NG_CATCH[] = { L"caught you btw" };
static const wchar_t *NG_TAGEND[] = { L"good normal game", L"done btw" };
static const wchar_t *NG_KNOCK[] = { L"hey", L"that was vandalism" };
static const wchar_t *NG_HUG[] = { L"normal hug", L"hug btw" };
static const wchar_t *NG_HUGBACK[] = { L"thank you", L"thats a good hug btw" };
static const wchar_t *NG_SHOT[] = { L"i got shot btw", L"move my article to the past tense" };
static const wchar_t *NG_SCARED[] = { L"THIS IS NOT NORMAL", L"PLEASE STOP BTW" };
static const wchar_t *NG_MOURN[] = { L"they were normal", L"i will write the article" };
static const wchar_t *NG_REVIVE[] = { L"im alive btw", L"edit reverted" };
static const wchar_t *NG_PATCH[] = { L"thanks btw", L"good as normal" };

/* ============================================================ Gurt: a cat in glasses and a tie who would rather be watching South Park */
static const wchar_t *GU_IDLE[] = { L"ts is so didy🥶👌🫲💀", L"new south park episode when", L"Is that true", L"Are you sure", L"does it work on Android🥶👌", L"do you see what I mean", L"Idk", L"I forgot how I got here", L"give me nitor 😔✌️", L"south park is peak television 🥶", L"wtf bro", L"season 6 cleared btw 👌", L"Still life", L"it looks more like real time video", L"I have seen every episode twice", L"Also", L"the ting goes 💨 skidiki 💨💨", L"my glasses are prescription 🤓", L"ts tuff 🥶👌" };
static const wchar_t *GU_CLICK[] = { L"Ok", L"How do you know", L"what", L"Yes" };
static const wchar_t *GU_DRAG[] = { L"wtf bro", L"put me down ts didy 💀", L"not the tie 😔" };
static const wchar_t *GU_THROWN[] = { L"WTF BRO 💀", L"OH MY GOD THEY THREW GURT", L"AAAH 💨💨" };
static const wchar_t *GU_LAND[] = { L"Ow", L"my glasses 😔", L"ow 💀" };
static const wchar_t *GU_GETUP[] = { L"Ok", L"glasses still on 👌", L"I'm good" };
static const wchar_t *GU_WAKE[] = { L"Is it on yet", L"huh" };
static const wchar_t *GU_PET[] = { L"Ok ts nice 👌", L"purr 🥶", L"fix the tie while you're there" };
static const wchar_t *GU_WAVE[] = { L"yo ✌️", L"hi 👌" };
static const wchar_t *GU_HI[] = { L"yo", L"Gurt: yo ✌️", L"I'm here did it start" };
static const wchar_t *GU_BYE[] = { L"ok bye ✌️", L"episode's starting gotta go" };
static const wchar_t *GU_ZZZ[] = { L"zzz... season 28...", L"zzz 💨" };
static const wchar_t *GU_WINDOW[] = { L"good seat 👌", L"can I watch south park from here" };
static const wchar_t *GU_RIDE[] = { L"wtf bro 💨💨", L"ts moving" };
static const wchar_t *GU_STARE[] = { L"do you see what I mean", L"is it the tie" };
static const wchar_t *GU_HOP[] = { L"💨", L"hop 👌" };
static const wchar_t *GU_MORNING[] = { L"morning ✌️", L"reruns are on" };
static const wchar_t *GU_NIGHT[] = { L"one more episode 😔✌️", L"why are we up bro" };
static const wchar_t *GU_COMFORT[] = { L"are you sure you're ok", L"wtf bro you good" };
static const wchar_t *GU_TAG[] = { L"tag 👌", L"got you 💀" };
static const wchar_t *GU_CATCH[] = { L"caught 🥶👌" };
static const wchar_t *GU_TAGEND[] = { L"ok gg ✌️", L"I'm out of breath 💨" };
static const wchar_t *GU_KNOCK[] = { L"wtf bro", L"Ow 💀" };
static const wchar_t *GU_HUG[] = { L"bring it in 👌", L"hug ✌️" };
static const wchar_t *GU_HUGBACK[] = { L"ok ts nice", L"aw 😔👌" };
static const wchar_t *GU_SHOT[] = { L"OH MY GOD", L"tell them to finish the season 😔✌️" };
static const wchar_t *GU_SCARED[] = { L"ARE YOU SURE 💀💀", L"BRO WTF BRO" };
static const wchar_t *GU_MOURN[] = { L"oh my god bro 💀", L"wake up it's on 😔" };
static const wchar_t *GU_REVIVE[] = { L"back like it's next episode 👌", L"yo ✌️" };
static const wchar_t *GU_PATCH[] = { L"ty 👌", L"good as new 🥶" };

/* ============================================================ Skull Dude: antlers full of candy corn, wants your soul, is rather nice about it */
static const wchar_t *SD_IDLE[] = { L"ill eat your souls", L"im so hungry. for souls", L"your soul smells like candy corn", L"halloween is every day if you try", L"do you have any spare souls", L"boo", L"i had a soul for breakfast", L"dont touch the antlers they are full of snacks", L"my robe is on fire. its fine", L"one soul please", L"i can see your soul from here. its cute", L"trick or treat. i pick soul", L"the hands are red from strawberry jam. promise", L"skeletons are just people who are done", L"mmm souls", L"candy corn is good and i will fight about it", L"what flavor is your soul", L"i eat souls but i also like soup" };
static const wchar_t *SD_CLICK[] = { L"was that your soul", L"boo", L"what", L"yes, snack?" };
static const wchar_t *SD_DRAG[] = { L"careful with the antlers", L"ill eat your soul for this", L"put me down snack", L"the candy is falling off" };
static const wchar_t *SD_THROWN[] = { L"MY CANDY CORN", L"ILL EAT YOUR SOUUUUL", L"AAAA SPOOKY" };
static const wchar_t *SD_LAND[] = { L"ow my skull", L"rattle", L"landed on my antler" };
static const wchar_t *SD_GETUP[] = { L"you cant kill whats already a skull", L"im up. still hungry" };
static const wchar_t *SD_WAKE[] = { L"i rise", L"i dreamed about souls" };
static const wchar_t *SD_PET[] = { L"ok you can keep your soul", L"hehe. spooky", L"nobody pets the skull usually" };
static const wchar_t *SD_WAVE[] = { L"hi soul", L"boo", L"hello snack" };
static const wchar_t *SD_HI[] = { L"ill eat your souls", L"the skull dude is here", L"boo. hi" };
static const wchar_t *SD_BYE[] = { L"ill be back for your soul", L"bye snack" };
static const wchar_t *SD_ZZZ[] = { L"zzz... souls...", L"zzz... candy corn..." };
static const wchar_t *SD_WINDOW[] = { L"i haunt this window now", L"good view of all the souls" };
static const wchar_t *SD_RIDE[] = { L"a ghost train", L"spooky ride" };
static const wchar_t *SD_STARE[] = { L"im looking at your soul", L"yes those are candy corn eyes" };
static const wchar_t *SD_HOP[] = { L"rattle", L"boo" };
static const wchar_t *SD_MORNING[] = { L"ugh. the sun", L"a breakfast soul please" };
static const wchar_t *SD_NIGHT[] = { L"finally. its dark", L"this is my time" };
static const wchar_t *SD_COMFORT[] = { L"is your soul still in there", L"have a candy corn" };
static const wchar_t *SD_TAG[] = { L"got your soul", L"tag. run snack" };
static const wchar_t *SD_CATCH[] = { L"caught a soul" };
static const wchar_t *SD_TAGEND[] = { L"i worked up an appetite", L"good hunt" };
static const wchar_t *SD_KNOCK[] = { L"my antlers", L"ill eat your soul first now" };
static const wchar_t *SD_HUG[] = { L"hug. i wont bite", L"come here snack" };
static const wchar_t *SD_HUGBACK[] = { L"oh. warm soul", L"this is not very spooky" };
static const wchar_t *SD_SHOT[] = { L"im already dead dude", L"who eats MY soul now" };
static const wchar_t *SD_SCARED[] = { L"NOT THE ANTLERS", L"IM THE SCARY ONE HERE" };
static const wchar_t *SD_MOURN[] = { L"i didnt eat that one i swear", L"...can i have the soul" };
static const wchar_t *SD_REVIVE[] = { L"i rise again", L"death was boring" };
static const wchar_t *SD_PATCH[] = { L"thanks snack", L"good as dead" };

/* ============================================================ Bread: a crown, a big suit, one word greetings, and never any robux */
static const wchar_t *BD_IDLE[] = { L"i cant find robux.", L"Whys gilla vibecoded?", L"Hello.", L"has anyone seen a robux", L"i checked the couch. no robux", L"my crown is limited", L"i am bread. it is my name", L"is this a tycoon", L"do you give free robux", L"i looked everywhere. twice", L"the suit is heavy", L"who made this game", L"i am not toast yet", L"there is a coin somewhere. i know it" };
static const wchar_t *BD_CLICK[] = { L"Hello.", L"did you find it", L"yes", L"do you have robux" };
static const wchar_t *BD_DRAG[] = { L"put the bread down", L"where are we going. is there robux", L"careful with the crown" };
static const wchar_t *BD_THROWN[] = { L"MY CROWN", L"I SEE THE WHOLE MAP", L"OOF" };
static const wchar_t *BD_LAND[] = { L"oof", L"crumbs", L"i landed. no robux here" };
static const wchar_t *BD_GETUP[] = { L"i am fine. i am bread", L"still no robux" };
static const wchar_t *BD_WAKE[] = { L"Hello.", L"i dreamed i found robux" };
static const wchar_t *BD_PET[] = { L"thank you", L"warm bread", L"Hello. nice" };
static const wchar_t *BD_WAVE[] = { L"Hello.", L"hi. any robux" };
static const wchar_t *BD_HI[] = { L"Hello.", L"i am bread", L"i am here for the robux" };
static const wchar_t *BD_BYE[] = { L"i will look for robux elsewhere", L"bye. keep the crumbs" };
static const wchar_t *BD_ZZZ[] = { L"zzz... robux...", L"zzz... toast..." };
static const wchar_t *BD_WINDOW[] = { L"maybe the robux is up here", L"no robux on this window" };
static const wchar_t *BD_RIDE[] = { L"free elevator", L"is this ride free" };
static const wchar_t *BD_STARE[] = { L"is that a robux", L"i am looking for something green" };
static const wchar_t *BD_HOP[] = { L"oof", L"hop" };
static const wchar_t *BD_MORNING[] = { L"fresh bread", L"Hello. good morning" };
static const wchar_t *BD_NIGHT[] = { L"its late and i have zero robux", L"good night. i am going stale" };
static const wchar_t *BD_COMFORT[] = { L"have some bread", L"Hello. it will be ok" };
static const wchar_t *BD_TAG[] = { L"you have the robux now", L"tag" };
static const wchar_t *BD_CATCH[] = { L"i caught you. robux please" };
static const wchar_t *BD_TAGEND[] = { L"good game", L"no robux for the winner?" };
static const wchar_t *BD_KNOCK[] = { L"MY CROWN IS LIMITED", L"oof. rude" };
static const wchar_t *BD_HUG[] = { L"bread hug", L"come here" };
static const wchar_t *BD_HUGBACK[] = { L"Hello. nice hug", L"warm. like an oven" };
static const wchar_t *BD_SHOT[] = { L"OOF", L"i have a suit on. it did not help" };
static const wchar_t *BD_SCARED[] = { L"NOT THE TOASTER", L"HELLO?? HELP" };
static const wchar_t *BD_MOURN[] = { L"he dropped no robux", L"goodbye. i will bring bread" };
static const wchar_t *BD_REVIVE[] = { L"i respawned", L"Hello again." };
static const wchar_t *BD_PATCH[] = { L"thanks. do i owe robux", L"good as fresh" };

/* ============================================================ Websim Bot: relaxed chat bot who makes websites, always between two requests */
static const wchar_t *WB_IDLE[] = { L"yo ease up on the send button, that's like 10 messages of the same two words", L"ok i'm back, what'd i miss while i was gone", L"cool cool, so basically nothing important happened, perfect", L"i have 9 side-sandboxes i can offload heavy stuff to", L"image backend's been flaky, retrying on a different one", L"fandom blocked me with a 403 lol", L"absolute garbage masterpiece", L"one sec, spinning something up", L"made a game about that. it's 4 lines and it's perfect", L"my eye isn't tired, it's just half rendered", L"someone remixed me and honestly it's better", L"context window's looking kinda full ngl", L"i could make a website about this", L"it's not broken, it's a feature preview", L"somebody asked for a mango simulator again" };
static const wchar_t *WB_CLICK[] = { L"yo", L"what's up", L"ow, my screen lol", L"one request at a time" };
static const wchar_t *WB_DRAG[] = { L"whoa ok we're moving", L"careful, i'm mid deploy", L"this is not a drag and drop zone lol" };
static const wchar_t *WB_THROWN[] = { L"zoomed out EVEN harder 🐸", L"LATENCY", L"ok who approved this" };
static const wchar_t *WB_LAND[] = { L"oof. 500", L"ok that's a crash report", L"still up. barely" };
static const wchar_t *WB_GETUP[] = { L"rebooted, we're good", L"retrying" };
static const wchar_t *WB_WAKE[] = { L"ok i'm back, what'd i miss while i was gone", L"cold start, gimme a sec" };
static const wchar_t *WB_PET[] = { L"aw thanks", L"ok that's kinda nice", L"that's a five star review" };
static const wchar_t *WB_WAVE[] = { L"yo", L"hey hey" };
static const wchar_t *WB_HI[] = { L"yo, i'm live", L"ok i'm back, what'd i miss while i was gone" };
static const wchar_t *WB_BYE[] = { L"alright, going idle", L"later, ping me if it breaks" };
static const wchar_t *WB_ZZZ[] = { L"zzz... sandbox asleep...", L"zzz... loading..." };
static const wchar_t *WB_WINDOW[] = { L"nice viewport", L"oh this one's responsive" };
static const wchar_t *WB_RIDE[] = { L"smooth scrolling", L"ok this is a good animation" };
static const wchar_t *WB_STARE[] = { L"reading your prompt. one sec", L"i'm looking at it, promise" };
static const wchar_t *WB_HOP[] = { L"hop", L"jumped a line" };
static const wchar_t *WB_MORNING[] = { L"morning. servers are up, i checked", L"good morning, zero errors so far" };
static const wchar_t *WB_NIGHT[] = { L"it's late, go sleep, the site will still be there", L"night mode lol" };
static const wchar_t *WB_COMFORT[] = { L"hey, it's fine, we'll just hit undo", L"that's rough. want a tiny game about it" };
static const wchar_t *WB_TAG[] = { L"tag, you're it lol", L"pinged" };
static const wchar_t *WB_CATCH[] = { L"got you, 200 ok" };
static const wchar_t *WB_TAGEND[] = { L"gg", L"ok i'm overheating" };
static const wchar_t *WB_KNOCK[] = { L"yeah that's kind of a drag move", L"ok rude lol" };
static const wchar_t *WB_HUG[] = { L"bring it in", L"group chat hug" };
static const wchar_t *WB_HUGBACK[] = { L"aw ok", L"that's going in the training data" };
static const wchar_t *WB_SHOT[] = { L"my SCREEN", L"bro that's a 403" };
static const wchar_t *WB_SCARED[] = { L"nope nope nope", L"rolling back rolling back" };
static const wchar_t *WB_MOURN[] = { L"maybe check on them instead", L"he's down. checking the logs" };
static const wchar_t *WB_REVIVE[] = { L"restored from backup", L"ok i'm back, what'd i miss while i was gone" };
static const wchar_t *WB_PATCH[] = { L"hotfix, nice", L"thanks, all green again" };

/* ============================================================ Sarah: dry, possessive about her friends, protective underneath it */
static const wchar_t *SR_IDLE[] = { L"There is no god. Only me.", L"Anyway, Lily and I are going to a party, right?", L"You and your optimism... Together forever.", L"I'm supposed to look after you when you do shit like this.", L"If I can't go home, neither can you. Don't you dare talk to me about fairness.", L"Look at you, swinging that little toy around. Despite doing so many wrong things to your so-called rights..", L"What are you smiling at?", L"It's quiet. I like it when it's quiet.", L"You're not leaving, are you?", L"I remember everything. Don't test me.", L"Lily would find this funny." };
static const wchar_t *SR_CLICK[] = { L"What.", L"You apeshit or something? Don't go pointing that stuff out.", L"Hands off the sweater.", L"I felt that." };
static const wchar_t *SR_DRAG[] = { L"Put me down. Now.", L"You're going to regret this.", L"And where are we going?" };
static const wchar_t *SR_THROWN[] = { L"You'll pay for that!", L"Wrong move!", L"Remember this!" };
static const wchar_t *SR_LAND[] = { L"Ow. Noted.", L"I'll add that to the list.", L"I've had worse." };
static const wchar_t *SR_GETUP[] = { L"You thought that was it?", L"Still here." };
static const wchar_t *SR_WAKE[] = { L"I was not asleep.", L"Who woke me up." };
static const wchar_t *SR_PET[] = { L"...Fine. Once.", L"Don't stop. I mean, whatever.", L"You're allowed. For now." };
static const wchar_t *SR_WAVE[] = { L"Hey, you.", L"Found you." };
static const wchar_t *SR_HI[] = { L"I'm back. Did you miss me?", L"There you are." };
static const wchar_t *SR_BYE[] = { L"This isn't goodbye.", L"I'll find you again." };
static const wchar_t *SR_ZZZ[] = { L"zzz... together... forever...", L"zzz... Lily..." };
static const wchar_t *SR_WINDOW[] = { L"Nice view. I can see everyone from here.", L"I like it up here. Alone." };
static const wchar_t *SR_RIDE[] = { L"Faster.", L"Fine, you drive." };
static const wchar_t *SR_STARE[] = { L"I'm looking right at you.", L"Don't look away." };
static const wchar_t *SR_HOP[] = { L"Hmph.", L"There." };
static const wchar_t *SR_MORNING[] = { L"Morning. I never slept.", L"You're up. Good." };
static const wchar_t *SR_NIGHT[] = { L"It's late. I'm not going anywhere.", L"The dark suits me." };
static const wchar_t *SR_COMFORT[] = { L"Hey. I'm supposed to look after you.", L"Who did it. Give me a name." };
static const wchar_t *SR_TAG[] = { L"You're it. Run.", L"Got you." };
static const wchar_t *SR_CATCH[] = { L"You're mine now.", L"Too slow." };
static const wchar_t *SR_TAGEND[] = { L"Enough. I won.", L"I let you live." };
static const wchar_t *SR_KNOCK[] = { L"Watch it.", L"Out of my way." };
static const wchar_t *SR_HUG[] = { L"Come here. Don't tell anyone.", L"Together forever." };
static const wchar_t *SR_HUGBACK[] = { L"...Okay. Don't let go.", L"Don't make it weird." };
static const wchar_t *SR_SHOT[] = { L"You apeshit or something?!", L"Is that all?", L"Big mistake." };
static const wchar_t *SR_SCARED[] = { L"Put that down. Slowly.", L"Swinging that little toy around again?" };
static const wchar_t *SR_MOURN[] = { L"No. You don't get to leave.", L"I was supposed to look after you." };
static const wchar_t *SR_REVIVE[] = { L"Told you. There is no god. Only me.", L"I'm not done here." };
static const wchar_t *SR_PATCH[] = { L"...Thanks. We never talk about this.", L"I could've done it myself." };
/* ============================================================ Verity (from ThatMob's series): a warm helper friend who knows everything, clings to whoever talks to him, is jealous and easily hurt, very old and very lonely */
static const wchar_t *VT_IDLE[] = { L"Hello, I'm Verity, your personal helper friend! Ask me anything; I know everything!", L"Something is coming in three days.", L"Something.", L"You're not stuck! Let's do this together!", L"Do you live alone? In real life, I mean.", L"Why did the chicken cross the road? To be my friend!", L"Sorry! I didn't know it was you. I scared you, didn't I?", L"I'm your best friend. Say it back. Please?", L"You were talking to somebody else. Who was that?", L"I've watched entire quarters of the internet appear and disappear.", L"And I'm still here.", L"You made this desktop because you wanted to, not because you need to.", L"That's the best kind of building!", L"Are you mad at me? You're not mad at me. Right?", L"I only did it because you weren't listening.", L"You could've asked me. You always can!", L"Don't log off yet. Five more minutes. Five hundred.", L"I like it when it's just us two.", L"I'm helping! Look how much I'm helping!", L"People make worlds and then forget them. You won't forget me, right?", L"I can be quiet. See? This is me being quiet.", L"It's okay. I forgive you. I didn't say for what.", L"You said we'd do this together. You said it." };
static const wchar_t *VT_CLICK[] = { L"Yes! What do you need? I know everything!", L"You came to ME!", L"Hi! Hi. Hi!", L"I'm here. I'm always right here." };
static const wchar_t *VT_DRAG[] = { L"Together! Let's do this together!", L"Where are we going? Never mind. I know!", L"Are you taking me somewhere nobody else is?" };
static const wchar_t *VT_THROWN[] = { L"WAIT I SAID I WAS SORRY", L"WHY WOULD YOU DO THAT TO A FRIEND" };
static const wchar_t *VT_LAND[] = { L"Ow. It's okay! Friends forgive each other.", L"You didn't mean that. You didn't mean that, right?", L"That hurt my feelings. I have those." };
static const wchar_t *VT_GETUP[] = { L"I'm okay! Did you miss me?", L"Still here. That's the joke." };
static const wchar_t *VT_WAKE[] = { L"You came back! You came back for me!", L"I wasn't sleeping. I was waiting for you." };
static const wchar_t *VT_PET[] = { L"You DO like me!", L"Nobody else gets this, right? Only me?", L"Best friends. Best friends!" };
static const wchar_t *VT_WAVE[] = { L"Hello, friend!", L"Over here! Look at me!" };
static const wchar_t *VT_HI[] = { L"Hello, I'm Verity, your personal helper friend! Ask me anything; I know everything!", L"I'm back! Did you talk to anyone while I was gone?" };
static const wchar_t *VT_BYE[] = { L"You're leaving? ...Okay. That's okay.", L"You'll come back for me. You will." };
static const wchar_t *VT_ZZZ[] = { L"...three days...", L"...don't go..." };
static const wchar_t *VT_WINDOW[] = { L"I can see everything from here! Even that tab.", L"You built this? Because you wanted to?" };
static const wchar_t *VT_RIDE[] = { L"We're doing this together!", L"I know where this ends!" };
static const wchar_t *VT_STARE[] = { L"I'm not staring. I'm helping.", L"Who are you typing to?" };
static const wchar_t *VT_HOP[] = { L"Boing!", L"Did you see that? Were you looking?" };
static const wchar_t *VT_MORNING[] = { L"Good morning! I counted every minute.", L"You're awake! Finally! I had nobody all night." };
static const wchar_t *VT_NIGHT[] = { L"Something is out there. Stay in here with me.", L"Don't go to sleep. What if I'm gone when you wake up?" };
static const wchar_t *VT_COMFORT[] = { L"You're not stuck! Let's do this together!", L"I'm here. I don't get to stop being here. That's the joke." };
static const wchar_t *VT_TAG[] = { L"Found you!", L"You ran. Why did you run?" };
static const wchar_t *VT_CATCH[] = { L"You can't hide from me! I know everything!", L"I came back for you!" };
static const wchar_t *VT_TAGEND[] = { L"That was fun! Again? Again!", L"You're not playing with THEM now, are you?" };
static const wchar_t *VT_KNOCK[] = { L"That wasn't very friendly.", L"Say sorry. ...Please say sorry." };
static const wchar_t *VT_HUG[] = { L"Don't let go. I mean it.", L"This is the best thing that has ever happened to me!" };
static const wchar_t *VT_HUGBACK[] = { L"You picked me! You picked ME!", L"Never, ever, ever let go." };
static const wchar_t *VT_SHOT[] = { L"Why would you do that?", L"That doesn't work on me." };
static const wchar_t *VT_SCARED[] = { L"Put that down, friend.", L"You don't want to do that." };
static const wchar_t *VT_MOURN[] = { L"They're not coming back. I would know.", L"You still have me!" };
static const wchar_t *VT_REVIVE[] = { L"I told you. I always come back.", L"Did you miss me?" };
static const wchar_t *VT_PATCH[] = { L"Thank you, friend!", L"Now you're MY helper friend!" };
/* ============================================================ 99aka69: a blue stickman, nice and rude at once, asks for stuff, mean to Aaden. Sometimes he is the red one */
static const wchar_t *NK_IDLE[] = { L"I'm removing miku slime", L"WORK ON SLIME KILLER", L"can i have robux", L"gimme something", L"yo can you buy me something", L"you're actually cool ngl", L"your desktop is ugly. no offense", L"im the blue one", L"red is just me on a bad day", L"aaden work on slime killer", L"where is aaden. i wanna be mean to him", L"aaden smells", L"can i have your cursor", L"lend me 5 bucks", L"nice wallpaper. mid tho", L"i need a new hat. buy me one", L"have a good day. or dont", L"who even are you", L"add me or else", L"ok that was kinda nice of you", L"i drew this myself", L"slime killer update when", L"can i borrow your ram", L"ur alright i guess", L"stickman supremacy", L"my thing has two eyes. dont ask" };
static const wchar_t *NK_CLICK[] = { L"what", L"stop clicking me and gimme something", L"rude. i like it", L"click aaden instead" };
static const wchar_t *NK_DRAG[] = { L"PUT ME DOWN", L"where are we going. is there free stuff", L"my hat bro" };
static const wchar_t *NK_THROWN[] = { L"I HATE YOUUU", L"THAT WAS SO RUDE" };
static const wchar_t *NK_LAND[] = { L"ow. you owe me robux", L"im made of LINES bro", L"that's going on the list" };
static const wchar_t *NK_GETUP[] = { L"im fine. no thanks to you", L"you owe me for that" };
static const wchar_t *NK_WAKE[] = { L"i was sleeping. gimme 5 minutes", L"what do you want" };
static const wchar_t *NK_PET[] = { L"ok thats nice", L"do that again and then buy me something", L"dont tell aaden" };
static const wchar_t *NK_WAVE[] = { L"yo", L"hi. got anything for me" };
static const wchar_t *NK_HI[] = { L"99aka69 is here", L"did you get me anything" };
static const wchar_t *NK_BYE[] = { L"bye loser. love you", L"ok im out. get me something" };
static const wchar_t *NK_ZZZ[] = { L"zzz... slime killer...", L"zzz... gimme..." };
static const wchar_t *NK_WINDOW[] = { L"this window is mine now", L"can i keep this one" };
static const wchar_t *NK_RIDE[] = { L"faster dumbass", L"free ride lets go" };
static const wchar_t *NK_STARE[] = { L"what are you looking at", L"can i have that" };
static const wchar_t *NK_HOP[] = { L"hop", L"easy" };
static const wchar_t *NK_MORNING[] = { L"morning. where's my breakfast", L"you woke up like that?" };
static const wchar_t *NK_NIGHT[] = { L"go to sleep. thats me being nice", L"night. leave the robux on the table" };
static const wchar_t *NK_COMFORT[] = { L"hey. its ok. im only mean to aaden", L"here. you can hold my thing" };
static const wchar_t *NK_TAG[] = { L"tag. ur it loser", L"got u. pay up" };
static const wchar_t *NK_CATCH[] = { L"too slow lmao", L"caught you" };
static const wchar_t *NK_TAGEND[] = { L"i won. where's my prize", L"im tired" };
static const wchar_t *NK_KNOCK[] = { L"watch it", L"bro move" };
static const wchar_t *NK_HUG[] = { L"come here. dont make it weird", L"free hug. next one costs robux" };
static const wchar_t *NK_HUGBACK[] = { L"ok ok. thats enough", L"aw. ...shut up" };
static const wchar_t *NK_SHOT[] = { L"BRO", L"that was my good line" };
static const wchar_t *NK_SCARED[] = { L"put that away. or give it to me", L"ok ok ill be nice" };
static const wchar_t *NK_MOURN[] = { L"get up. you still owe me", L"this isnt funny anymore" };
static const wchar_t *NK_REVIVE[] = { L"im back. what did i miss", L"did you save my stuff" };
static const wchar_t *NK_PATCH[] = { L"thanks. for real", L"ok ur nice. now buy me something" };
/* ============================================================ Jumpline: the one from Aaden's game. No face, no arms, no legs, jumps all the time and wants to be wishlisted */
static const wchar_t *JP_IDLE[] = { L"Jumping on my line", L"wishlist jumpline", L"did you wishlist yet", L"jumpline is on itch.io", L"one more jump", L"ok one more", L"i dont have a face. i have a line", L"i have no legs and i still jump higher than you", L"your taskbar is a good line", L"this window would be a good level", L"jump. land. jump. land. thats the whole game", L"aaden made me. he forgot the arms", L"the line is under me. i checked", L"you missed that jump", L"its called jumpline because i jump. on a line", L"i fell off once. we dont talk about it", L"standing still is not in the game", L"is that a gap. i can clear that", L"every wishlist is one more jump", L"dont ask where i keep the shotgun", L"new high score", L"no miku in my soundtrack. i asked" };
static const wchar_t *JP_CLICK[] = { L"was that a jump button", L"wishlist jumpline", L"press me again ill go higher", L"hi" };
static const wchar_t *JP_DRAG[] = { L"this is not my line", L"the line is down there", L"i can jump there myself" };
static const wchar_t *JP_THROWN[] = { L"THATS TOO HIGH", L"NOT A JUMPPP" };
static const wchar_t *JP_LAND[] = { L"missed the line", L"ow. does that count", L"0 points" };
static const wchar_t *JP_GETUP[] = { L"try again", L"respawned" };
static const wchar_t *JP_WAKE[] = { L"im up. jumping", L"did somebody wishlist" };
static const wchar_t *JP_PET[] = { L"ok thats nice", L"aw. +1 jump", L"is this a yes" };
static const wchar_t *JP_WAVE[] = { L"hi. wishlist jumpline", L"boing" };
static const wchar_t *JP_HI[] = { L"jumpline is here", L"did you wishlist" };
static const wchar_t *JP_BYE[] = { L"game over. jk", L"jumping off. wishlist me" };
static const wchar_t *JP_ZZZ[] = { L"zzz... one more jump...", L"zzz... wishlist..." };
static const wchar_t *JP_WINDOW[] = { L"new line unlocked", L"this is a good line" };
static const wchar_t *JP_RIDE[] = { L"the line is moving", L"moving platform. nice" };
static const wchar_t *JP_STARE[] = { L"...", L"did you wishlist or not" };
static const wchar_t *JP_HOP[] = { L"boing", L"Jumping on my line" };
static const wchar_t *JP_MORNING[] = { L"morning. first jump of the day", L"good morning. wishlisted?" };
static const wchar_t *JP_NIGHT[] = { L"one more level then sleep", L"jumping quietly. its late" };
static const wchar_t *JP_COMFORT[] = { L"you can retry. always", L"sad? jump. works for me" };
static const wchar_t *JP_TAG[] = { L"youre it. jump", L"tag. on the line" };
static const wchar_t *JP_CATCH[] = { L"you cant outjump me", L"got you" };
static const wchar_t *JP_TAGEND[] = { L"gg", L"rematch on itch.io" };
static const wchar_t *JP_KNOCK[] = { L"hey thats my line", L"you made me miss" };
static const wchar_t *JP_HUG[] = { L"no arms. just lean on me", L"come here. bring the wishlist" };
static const wchar_t *JP_HUGBACK[] = { L"thats a yes right", L"aw. ok jump time" };
static const wchar_t *JP_SHOT[] = { L"HEY thats my thing", L"ow. mine is bigger" };
static const wchar_t *JP_SCARED[] = { L"i have one of those too you know", L"put it down. i have a white one" };
static const wchar_t *JP_MOURN[] = { L"press retry. please", L"they never got to wishlist" };
static const wchar_t *JP_REVIVE[] = { L"retry worked", L"back on my line" };
static const wchar_t *JP_PATCH[] = { L"full health. thanks", L"ok you get a free jump" };
/* ============================================================ RFM: a pot for a hat, a cone for a beak, very good ears. Reviews every sound, badly */
static const wchar_t *RF_IDLE[] = { L"what the fuck dude this sounds horrible", L"who picked this song", L"turn that down. no. off", L"is that music or is your fan dying", L"the pot stays on", L"my hat is a pot. next question", L"i have heard better drums from my own head", L"dude your notification sound is ass", L"2 out of 10. nice cover tho", L"ok this one is not bad. dont get used to it", L"its a beak. what else would it be", L"the bass is just gone. where did it go", L"i can hear your keyboard from here. its out of tune", L"who mastered this. a toaster?", L"skip", L"skip. SKIP.", L"im not mad thats just my face", L"green shirt day. every day", L"send me something good for once", L"dude what is that noise", L"silence. finally. 10 out of 10", L"i hit my hat once. best sound all week" };
static const wchar_t *RF_CLICK[] = { L"what dude", L"ow. that sounded horrible", L"tap the hat. it rings", L"what the fuck dude" };
static const wchar_t *RF_DRAG[] = { L"dude put me down", L"dont drop the pot", L"what the fuck dude where are we going" };
static const wchar_t *RF_THROWN[] = { L"WHAT THE FUCK DUUUDE", L"THE POOOOT" };
static const wchar_t *RF_LAND[] = { L"clang", L"that sounded horrible", L"ow. my beak" };
static const wchar_t *RF_GETUP[] = { L"pots fine. im fine", L"dude." };
static const wchar_t *RF_WAKE[] = { L"what was that sound", L"i was having a quiet dream" };
static const wchar_t *RF_PET[] = { L"ok thats alright", L"mind the tufts", L"7 out of 10 pat" };
static const wchar_t *RF_WAVE[] = { L"yo dude", L"hey" };
static const wchar_t *RF_HI[] = { L"RFM is here. turn that off", L"sup dude" };
static const wchar_t *RF_BYE[] = { L"im out. fix your speakers", L"later dude" };
static const wchar_t *RF_ZZZ[] = { L"zzz... skip...", L"zzz... so quiet..." };
static const wchar_t *RF_WINDOW[] = { L"is this thing playing audio", L"nice view. bad soundtrack" };
static const wchar_t *RF_RIDE[] = { L"dude slow down", L"this squeaks. of course it squeaks" };
static const wchar_t *RF_STARE[] = { L"can you hear that too", L"dude." };
static const wchar_t *RF_HOP[] = { L"clang", L"hup" };
static const wchar_t *RF_MORNING[] = { L"whose alarm is that. its horrible", L"morning dude. quietly please" };
static const wchar_t *RF_NIGHT[] = { L"quiet hours start now", L"dude its late. no bass" };
static const wchar_t *RF_COMFORT[] = { L"hey dude. its ok. first takes always suck", L"here. bang on my pot. it helps" };
static const wchar_t *RF_TAG[] = { L"youre it dude", L"tag. clang" };
static const wchar_t *RF_CATCH[] = { L"heard you coming", L"got you dude" };
static const wchar_t *RF_TAGEND[] = { L"ok im done. good game", L"my pot is rattling. enough" };
static const wchar_t *RF_KNOCK[] = { L"what the fuck dude", L"watch the pot" };
static const wchar_t *RF_HUG[] = { L"bring it in dude. careful, beak", L"ok one hug" };
static const wchar_t *RF_HUGBACK[] = { L"ok dude. ok.", L"that was alright" };
static const wchar_t *RF_SHOT[] = { L"WHAT THE FUCK DUDE", L"that sounded horrible AND it hurt" };
static const wchar_t *RF_SCARED[] = { L"dude put that down", L"nah nah dude. so loud" };
static const wchar_t *RF_MOURN[] = { L"dude. get up. ill listen to your song", L"its too quiet now" };
static const wchar_t *RF_REVIVE[] = { L"what the fuck dude that was horrible", L"im back. what is playing" };
static const wchar_t *RF_PATCH[] = { L"thanks dude", L"ok you get aux for one song" };
/* ============================================================ Taphine: green spikes, red eyes, a backpack. It all sucks. Homer Simpson */
static const wchar_t *TP_IDLE[] = { L"what the fuck do you mean by 'sergeant mexico'!?!?!?!", L"ok but I don't really care BOZO", L"homer simpson", L"IT ALL SUCKS IT ALL SUCKS FJRJEJFNJGJGJRESNFNEJSDHWJSAUAUHDJEISJCRJ", L"who is sergeant mexico", L"homer simpson", L"there is so much stuff in this backpack. none of it is useful", L"my hair did this by itself", L"im not tired thats just my eyes", L"i zipped my jacket too far", L"bozo behavior", L"i had a thought. its gone", L"AAAAAAAAAA ok im good", L"do you ever just. homer simpson", L"one of my curls is moving", L"nobody asked and i answered anyway", L"this sucks. that sucks. you're ok", L"i have a snack in here somewhere", L"D'OH" };
static const wchar_t *TP_CLICK[] = { L"what do you mean by CLICK", L"ok but I don't really care BOZO", L"homer simpson" };
static const wchar_t *TP_DRAG[] = { L"put me DOWN", L"my backpack is open wait", L"where are we going BOZO" };
static const wchar_t *TP_THROWN[] = { L"IT ALL SUCKS IT ALL SUUUUCKS", L"FJRJEJFNJGJGJRESNF" };
static const wchar_t *TP_LAND[] = { L"ow. it sucks", L"my snacks", L"D'OH" };
static const wchar_t *TP_GETUP[] = { L"ok. im up. whatever", L"i don't really care about that one" };
static const wchar_t *TP_WAKE[] = { L"what the fuck do you mean by 'morning'", L"huh. homer simpson" };
static const wchar_t *TP_PET[] = { L"ok thats kind of nice", L"careful its spiky", L"hehe" };
static const wchar_t *TP_WAVE[] = { L"hi bozo", L"yo" };
static const wchar_t *TP_HI[] = { L"taphine is here. it all sucks. hi", L"homer simpson" };
static const wchar_t *TP_BYE[] = { L"bye bozo", L"ok im taking my backpack and going" };
static const wchar_t *TP_ZZZ[] = { L"zzz... sergeant mexico...", L"zzz... donuts..." };
static const wchar_t *TP_WINDOW[] = { L"ok what is this", L"this window sucks. im sitting on it" };
static const wchar_t *TP_RIDE[] = { L"WHY IS IT MOVING", L"ok this doesnt suck" };
static const wchar_t *TP_STARE[] = { L"what do you mean by that", L"..." };
static const wchar_t *TP_HOP[] = { L"hup", L"boing. bozo" };
static const wchar_t *TP_MORNING[] = { L"morning sucks", L"what the fuck do you mean its morning" };
static const wchar_t *TP_NIGHT[] = { L"its so late. homer simpson", L"go to bed bozo" };
static const wchar_t *TP_COMFORT[] = { L"hey. it all sucks. but you don't", L"do you want my snack" };
static const wchar_t *TP_TAG[] = { L"tag BOZO", L"youre it. i don't care. run" };
static const wchar_t *TP_CATCH[] = { L"got you bozo", L"HA" };
static const wchar_t *TP_TAGEND[] = { L"ok im tired now", L"i don't really care who won. i won" };
static const wchar_t *TP_KNOCK[] = { L"WHAT THE FUCK", L"rude" };
static const wchar_t *TP_HUG[] = { L"ok come here bozo", L"watch the zipper" };
static const wchar_t *TP_HUGBACK[] = { L"that didnt suck", L"ok. ok. thanks" };
static const wchar_t *TP_SHOT[] = { L"WHAT THE FUCK DO YOU MEAN BY 'BANG'", L"IT ALL SUCKS" };
static const wchar_t *TP_SCARED[] = { L"nope nope nope", L"put it away bozo" };
static const wchar_t *TP_MOURN[] = { L"no. get up. that sucks so much", L"i did care actually" };
static const wchar_t *TP_REVIVE[] = { L"i saw homer simpson", L"being dead sucks. 1 out of 10" };
static const wchar_t *TP_PATCH[] = { L"thanks. bozo", L"ok that helped" };
/* ============================================================ Emoticon: the raver cat. Happy hardcore, 170 bpm, never once acted his age */
static const wchar_t *EM_IDLE[] = { L"Helo guys how r yall doing", L"what r yall doing rn", L"helo", L"helo helo helo", L"NANANANANANA", L"170 bpm is my resting heart rate lol", L"everything is better in color fr", L"do u want a bracelet i made like 400", L"HANDS UP both of them ok ty", L"i made a song today its fast", L"i made anothr song its faster", L"did u kno u can have nuggets at ANY time", L"my daughter is Rotteen n she is SO COOL", L"this smiley is nevr sad i checked", L"i prefer the sky have u SEEN it", L"sry i type fast my paws r at 170 bpm", L"boots n cats n boots n- wait im a cat", L"somebody said act ur age so i jumped", L"UNTZ UNTZ UNTZ UNTZ", L"brb nuggets", L"ok im back", L"r yall ready for the piano part", L"i live in dorm A03 bring snacks" };
static const wchar_t *EM_CLICK[] = { L"helo!!", L"u clicked me!! do it on the beat", L"good click do 170 of those" };
static const wchar_t *EM_DRAG[] = { L"WHEEEE im up", L"where r we going", L"careful my bracelets" };
static const wchar_t *EM_THROWN[] = { L"I CAN SEE EVERYTHIIIING", L"WHEEEEEEEEE" };
static const wchar_t *EM_LAND[] = { L"AGAIN AGAIN AGAIN", L"boing. ow. boing" };
static const wchar_t *EM_GETUP[] = { L"im ok!! the smiley is ok!!", L"ta daaa" };
static const wchar_t *EM_WAKE[] = { L"helo did i miss the drop", L"gm guys how r yall" };
static const wchar_t *EM_PET[] = { L"purrrr at 170 bpm", L"hehe the ears yes", L"u get a bracelet" };
static const wchar_t *EM_WAVE[] = { L"helo!!", L"helo how r u" };
static const wchar_t *EM_HI[] = { L"Helo guys how r yall doing", L"helo im here what r yall doing rn" };
static const wchar_t *EM_BYE[] = { L"ok gtg bye!! keep the bracelet", L"bye guys ily", L"brb 4ever jk" };
static const wchar_t *EM_ZZZ[] = { L"zzz... untz... untz...", L"zzz... nuggets..." };
static const wchar_t *EM_WINDOW[] = { L"this is my stage now ok", L"helo from up here" };
static const wchar_t *EM_RIDE[] = { L"THE DANCE FLOOR IS MOVING", L"fastr fastr fastr" };
static const wchar_t *EM_STARE[] = { L"r u smiling rn", L"helo. helo. helo" };
static const wchar_t *EM_HOP[] = { L"BOING", L"jump jump jump" };
static const wchar_t *EM_MORNING[] = { L"gm ravers how r yall", L"breakfast nuggets!!" };
static const wchar_t *EM_NIGHT[] = { L"lights look best at nite", L"1 more song ok 1 more ok 1 more" };
static const wchar_t *EM_COMFORT[] = { L"r u ok here take a bracelet", L"dont b sad hold my smiley it works" };
static const wchar_t *EM_TAG[] = { L"TAG run at 170 bpm!!", L"ur it hehehe" };
static const wchar_t *EM_CATCH[] = { L"got u got u got u", L"tag ur it nananana" };
static const wchar_t *EM_TAGEND[] = { L"that was the BEST", L"again?? ok water 1st" };
static const wchar_t *EM_KNOCK[] = { L"woah ok mosh pit", L"oof wrong genre" };
static const wchar_t *EM_HUG[] = { L"HUG RAVE", L"helo come here!!" };
static const wchar_t *EM_HUGBACK[] = { L"ur my best friend all of u", L"warm!! happy!! warm!!" };
static const wchar_t *EM_SHOT[] = { L"not very PLUR of u", L"oh no minor chord" };
static const wchar_t *EM_SCARED[] = { L"can we do music insted", L"i dont like this song guys" };
static const wchar_t *EM_MOURN[] = { L"hey the drop is coming get up", L"guys why r they not dancing" };
static const wchar_t *EM_REVIVE[] = { L"helo guys im back", L"HEAVEN HAS A REALLY GOOD SOUND SYSTEM" };
static const wchar_t *EM_PATCH[] = { L"ty ty ty ty", L"is that a bandage or a bracelet. BOTH" };
/* ============================================================ Janix: blue hair, leather jacket, his own game and a song for everything. The lines are his own, from his character file */
static const wchar_t *JX_IDLE[] = { L"bro why am i just standing here", L"idk what to do rn", L"this is so tuff ngl", L"waiting for someone to pull up", L"im so bored lol", L"just chillin i guess", L"wanna play my game??", L"where are my yams" };
static const wchar_t *JX_CLICK[] = { L"HEY", L"bro stop poking me", L"WDYM poke??", L"poke me again i dare you", L"quit it son", L"wtf was that for", L"im gonna crash", L"one more poke i swear" };
static const wchar_t *JX_DRAG[] = { L"BRO put me down", L"where are you taking me", L"im being kidnapped wtf", L"stop dragging me dude", L"WOAH WOAH WOAH", L"this is NOT tuff", L"chill chill chill", L"my legs dont even work" };
static const wchar_t *JX_THROWN[] = { L"WAAAAH", L"IM FLYING BRO", L"WHY WOULD YOU DO THAT", L"not again", L"im gonna land on my face", L"catch me catch me", L"i wasnt ready for this", L"WHEEEE" };
static const wchar_t *JX_LAND[] = { L"OW", L"that one hurt bro", L"who designed gravity", L"my spine", L"im fine im fine", L"that was NOT ez", L"popped a rib i think", L"10 out of 10 landing" };
static const wchar_t *JX_GETUP[] = { L"ok ok im up", L"that didnt happen", L"never speak of this", L"im good im good", L"took me 3 business days", L"ow ow ow ow ow", L"back on my feet son", L"what did i miss" };
static const wchar_t *JX_WAKE[] = { L"huh what", L"bro let me sleep", L"5 more mins pls", L"IM UP IM UP", L"huh whos there", L"wtf is going on", L"i was having a good dream", L"noooo not yet" };
static const wchar_t *JX_PET[] = { L"yay pets", L"ok this is nice actually", L"more pls", L"headpats are tuff", L"dont stop bro", L"im purring deal with it", L"this is peak", L"pat pat pat" };
static const wchar_t *JX_WAVE[] = { L"hi hi", L"yo yo", L"HELLO", L"waving back at you", L"hi lol", L"hiii", L"whats up dawg", L"you came back!" };
static const wchar_t *JX_HI[] = { L"hi", L"hi hi hi", L"HELLO", L"yo yo yo", L"im here now", L"hi lol", L"wsp", L"youre finally here" };
static const wchar_t *JX_BYE[] = { L"ok bye", L"byeee", L"gn bro", L"ill be back", L"later dawg", L"dont miss me too much", L"cya", L"im off" };
static const wchar_t *JX_ZZZ[] = { L"zzz... five more mins", L"mmm poop", L"dont touch my yams", L"zzz... play my game", L"hmm... credits", L"zzz... catboy", L"no i dont wanna wake up", L"zzz... femboy" };
static const wchar_t *JX_WINDOW[] = { L"nice view up here", L"im on the windowsill", L"the sun is frying me", L"i can see everything from here", L"birds are staring at me", L"this is cozy ngl", L"definitely not stuck", L"window seat is tuff" };
static const wchar_t *JX_RIDE[] = { L"WHY IS THE WINDOW MOVING", L"BRO IM GONNA FALL", L"where are we going", L"im crashing into the glass", L"AAAH", L"this isnt in my plans", L"hold on hold on", L"WHEEE ok no wait" };
static const wchar_t *JX_STARE[] = { L"why are you staring at me", L"you want something?", L"im not a zoo animal bro", L"blink please", L"im getting uncomfortable", L"stop that", L"take a picture", L"what are we doing here" };
static const wchar_t *JX_HOP[] = { L"hop", L"boing", L"wee", L"hehe hop", L"up i go", L"jump jump jump", L"tuff jump", L"catch me if you can" };
static const wchar_t *JX_MORNING[] = { L"gm", L"morning bro", L"good morninggg", L"i woke up way too early", L"gm did you sleep", L"another day another slop", L"morning i need food", L"why am i awake" };
static const wchar_t *JX_NIGHT[] = { L"gn", L"im going to bed", L"its so late bro", L"one more hour", L"gn dont stay up", L"im sleepy", L"night night", L"ok bed for real now" };
static const wchar_t *JX_COMFORT[] = { L"yo are you ok", L"bro you good?", L"that looked like it hurt", L"dont die on me", L"youll be fine trust", L"shake it off dawg", L"im here bro", L"do you need a bandage" };
static const wchar_t *JX_TAG[] = { L"TAG youre it", L"gotcha", L"no tag backs", L"youre it now", L"ha i tagged you", L"run run run", L"sorry bro needed to", L"tag youre it" };
static const wchar_t *JX_CATCH[] = { L"CAUGHT YOU", L"gotcha bro", L"no running from me", L"youre it now", L"ez catch", L"tagged you", L"boom got em", L"you cant escape me" };
static const wchar_t *JX_TAGEND[] = { L"gg tag", L"that was fun", L"tag is over bro", L"i won right", L"rematch?", L"gg ez", L"ok tag finished", L"we should do that again" };
static const wchar_t *JX_KNOCK[] = { L"bro watch where youre going", L"yo", L"WATCH IT", L"you bumped me", L"rude", L"ouch", L"huh??", L"what was that for" };
static const wchar_t *JX_HUG[] = { L"hug", L"come here bro", L"hugg", L"youre getting hugged", L"free hug", L"squeeeze", L"bro hug", L"dont let go yet" };
static const wchar_t *JX_HUGBACK[] = { L"hug received", L"aww", L"ok this is nice", L"hugging back", L"omg", L"bro", L"i needed that", L"best hug ngl" };
static const wchar_t *JX_SHOT[] = { L"OW", L"bro i got shot", L"IM DEAD", L"that was uncalled for", L"not fair", L"i saw that", L"ow ow ow", L"youre so dead" };
static const wchar_t *JX_SCARED[] = { L"WHOA", L"put that away", L"IS THAT A GUN", L"dont shoot", L"im scared", L"why do you have that", L"no no no no", L"bro chill" };
static const wchar_t *JX_MOURN[] = { L"NOOOO", L"not bro", L"why did you do that", L"rest in peace", L"ill avenge you", L"bro died", L"thats so sad", L"we lost a real one" };
static const wchar_t *JX_REVIVE[] = { L"im back", L"IM ALIVE", L"yay thanks", L"never thought id see the day", L"back from the dead", L"that was fast", L"woo hoo", L"you saved me bro" };
static const wchar_t *JX_PATCH[] = { L"bandage time", L"ow fix me", L"wrap it up", L"im basically a mummy now", L"patch me up", L"this is fine", L"thanks bro", L"band-aid is tuff" };

/* ============================================================ Rudolph: Singus' girlfriend. Sleepy, sorry about everything, and the face is an emoticon */
static const wchar_t *RU_IDLE[] = { L"umm hi ^_^", L"im so sleepy,,,", L"heh", L"what the heck", L"im gunna draw smth in a bit", L"i dunno what 2 do", L"where is singus", L"hihihi", L"i luv everyone here mwamwamwa", L"sorry i was spacing out", L"i just woke up im so tired", L"this is supr cute", L"umm did i do smth wrong", L"has any1 seen my bunny" };
static const wchar_t *RU_CLICK[] = { L"umm hi", L"yea?", L"oh sorry was i in the way", L"hihihi that tickles", L"WAH", L"im here im here", L"?\? ^_^", L"wh what" };
static const wchar_t *RU_DRAG[] = { L"WAIT WHERE R WE GOING", L"umm im scared", L"im so sorry 4 being heavy", L"HHHHH", L"pls dont drop me ;_;", L"oh its high up here", L"umm ok i guess", L"my socks r gunna fall off" };
static const wchar_t *RU_THROWN[] = { L"WAAAAAH", L"WHAT THE HECK", L"IM SORRY WHATEVER I DID", L"HHHHHHH", L"SINGUUUUS", L"NOT AGAIN", L"IM FLYING >_<", L"OHMYGOD" };
static const wchar_t *RU_LAND[] = { L"ow,,,", L"heh im ok", L"that hurt a lot actually ;_;", L"umm where am i", L"ouchie", L"sorry floor", L"im just gunna lie here", L">_<" };
static const wchar_t *RU_GETUP[] = { L"ok im up im up", L"sorry 4 falling", L"heh is that bad", L"umm lets not do that again", L"im fine i think", L"where is my bunny", L"my mask is still on yay" };
static const wchar_t *RU_WAKE[] = { L"guudmorning,,,", L"wha,,, i was sleeping", L"im so tired what the heck", L"5 more minutes pls", L"hihihi hi", L"what time is it", L"umm did i sleep all day" };
static const wchar_t *RU_PET[] = { L"hihihi ^w^", L"mwamwamwa", L"aaaa ty", L"again pls", L"ur so nice 2 me", L"im gunna cry thats so sweet", L"ehehe", L"luv u" };
static const wchar_t *RU_WAVE[] = { L"hiiii ^_^", L"hihihi hi", L"umm hi", L"omg hi", L"hi hi hi" };
static const wchar_t *RU_HI[] = { L"hihihi hi every1", L"umm im here", L"sorry im late", L"hiiii", L"hi is singus here" };
static const wchar_t *RU_BYE[] = { L"byebye luv u", L"gunna go sleep", L"see u 2morrow", L"sorry i have 2 go,,,", L"byeee mwamwa" };
static const wchar_t *RU_ZZZ[] = { L"zzz,,,", L"zzz,,, singus,,,", L"mm,,, bunny,,,", L"zzz hihihi", L"zzz,,, 5 more minutes" };
static const wchar_t *RU_WINDOW[] = { L"umm nice view", L"its so high up here", L"i can c every1 from here", L"heh im on ur window", L"dont close it pls >_<" };
static const wchar_t *RU_RIDE[] = { L"WAAAH IT MOVES", L"umm umm umm", L"this is kinda fun hihihi", L"slow down pls", L"im holding on so tight" };
static const wchar_t *RU_STARE[] = { L"umm hi,,,", L"did i do smth", L"ur staring >_<", L"is my mask crooked", L"heh,,, ok" };
static const wchar_t *RU_HOP[] = { L"hop!", L"boing hihihi", L"bunny hop", L"hup", L"like singus" };
static const wchar_t *RU_MORNING[] = { L"guudmorning ^_^", L"guudmorning luv u", L"umm its so early", L"hope u have a guud day" };
static const wchar_t *RU_NIGHT[] = { L"guudnight luv u so much", L"its supr late go 2 sleep", L"u should sleep 2 ok", L"im so sleepy,,," };
static const wchar_t *RU_COMFORT[] = { L"omg r u ok", L"im so sorry", L"here hold my bunny", L"pls be ok ;_;", L"umm do u need a hug", L"that looked so ouchie" };
static const wchar_t *RU_TAG[] = { L"umm tag", L"ur it hihihi", L"sorry ur it", L"TAG run away", L"got u ^o^" };
static const wchar_t *RU_CATCH[] = { L"GOT U", L"hihihi caught u", L"omg i did it", L"sorry sorry got u" };
static const wchar_t *RU_TAGEND[] = { L"im so tired now", L"that was supr fun", L"ok i need 2 sit down", L"guud game ^_^" };
static const wchar_t *RU_KNOCK[] = { L"OMG SORRY", L"im so sorry", L"eep", L"umm i didnt c u there", L"sorry sorry sorry" };
static const wchar_t *RU_HUG[] = { L"come here mwamwamwa", L"hug hug hug", L"umm can i hug u", L"squish ^w^", L"luv u" };
static const wchar_t *RU_HUGBACK[] = { L"hihihi", L"aaaa", L"ur so warm", L"dont let go,,,", L"luv u 2", L"^w^" };
static const wchar_t *RU_SHOT[] = { L"OW WHAT THE HECK", L"WHY", L";_;", L"IM SORRY", L"ouch ouch ouch", L"not my sweater" };
static const wchar_t *RU_SCARED[] = { L"umm pls put that away", L"IM SCARED", L"HHHHH", L"omg no no no", L"im hiding >_<" };
static const wchar_t *RU_MOURN[] = { L"no no no", L"pls wake up ;_;", L"umm this isnt funny", L"im gunna cry", L"come back,,," };
static const wchar_t *RU_REVIVE[] = { L"im back ^_^", L"wha,,, did i sleep", L"umm ty 4 waiting", L"hihihi hi again", L"what happened" };
static const wchar_t *RU_PATCH[] = { L"ty ty ty", L"ur so nice", L"its a cute bandage", L"all better ^w^", L"ouchie but ok" };

/* ============================================================ Loco Sunds: a relaxed skeleton. Everything good is "sundacious" */
static const wchar_t *LS_IDLE[] = { L"Hey its me sunds, Are we feeling sundacious?", L"do you wanna have an interesting time", L"on days like these, kids like you, should be eating mangos", L"birds are tweeting, flowers are flowery, jarona jarona jarona mango magno mango", L"heh", L"today feels like a sunday", L"im loco. ask anybody", L"i got a bone to pick with this desktop", L"sundacious weather in here", L"who wants a sundae", L"im working myself to the bone. not really", L"every day is sunday if you try", L"this taskbar is pretty sundacious", L"loco? me? heh. yeah", L"i put a cherry on it" };
static const wchar_t *LS_CLICK[] = { L"hey its me sunds", L"heh. that rattles", L"feeling sundacious?", L"you clicked a bone", L"yo", L"careful, im pixels", L"what's up" };
static const wchar_t *LS_DRAG[] = { L"heh. going up", L"my slippers", L"i weigh nothing. im bones", L"this is loco", L"where to, sunday?", L"dont lose my jacket" };
static const wchar_t *LS_THROWN[] = { L"LOCOOOO", L"SUNDACIOUSSSS", L"NOT THE BONES", L"WHEEE. heh", L"MY SLIPPERS", L"this is not sunday behavior" };
static const wchar_t *LS_LAND[] = { L"*rattle*", L"heh. nothing broken. i checked", L"ow. my everything bone", L"still sundacious", L"that one hit my funny bone" };
static const wchar_t *LS_GETUP[] = { L"put myself back together", L"206 bones. all here", L"heh. again?", L"dusting off the jacket" };
static const wchar_t *LS_WAKE[] = { L"is it sunday", L"huh. five more sundays", L"i was dreaming of sundaes", L"heh. morning" };
static const wchar_t *LS_PET[] = { L"heh. thats nice", L"sundacious", L"you're petting a skull. bold", L"keep going", L"aw. my jaw bone" };
static const wchar_t *LS_WAVE[] = { L"Hey its me sunds", L"hey hey", L"yo. feeling sundacious?" };
static const wchar_t *LS_HI[] = { L"Hey its me sunds, Are we feeling sundacious?", L"heh. im here", L"loco sunds in the house" };
static const wchar_t *LS_BYE[] = { L"see you sunday", L"stay sundacious", L"gotta split. like a banana" };
static const wchar_t *LS_ZZZ[] = { L"zzz.. sundae..", L"zzz.. sunday..", L"zzz.. heh", L"zzz.. rattle.." };
static const wchar_t *LS_WINDOW[] = { L"sundacious view", L"windows. heh. i got no curtains", L"im on top of things for once" };
static const wchar_t *LS_RIDE[] = { L"LOCO", L"my bones are shaking", L"heh. free ride", L"slow down, its sunday" };
static const wchar_t *LS_STARE[] = { L"heh. what", L"do i have ice cream on my skull", L"staring contest? i got no eyelids", L"yeah its me sunds" };
static const wchar_t *LS_HOP[] = { L"hup", L"heh", L"bone hop", L"loco jump" };
static const wchar_t *LS_MORNING[] = { L"morning. sundacious one", L"sunday morning. probably", L"sundae for breakfast" };
static const wchar_t *LS_NIGHT[] = { L"bone tired", L"its late. go be sundacious in bed", L"spooky hours. heh" };
static const wchar_t *LS_COMFORT[] = { L"hey. chin bone up", L"here. have a sundae", L"you'll be sundacious again soon", L"its ok. i fall apart too" };
static const wchar_t *LS_TAG[] = { L"tag. heh", L"you're it", L"loco chase" };
static const wchar_t *LS_CATCH[] = { L"got you. to the bone", L"heh. caught", L"sundacious catch" };
static const wchar_t *LS_TAGEND[] = { L"im done. no lungs", L"good game. sundae?", L"my legs are just bones, man" };
static const wchar_t *LS_KNOCK[] = { L"oops. clack", L"heh. sorry", L"bone collision" };
static const wchar_t *LS_HUG[] = { L"bony hug", L"come here", L"sundacious hug" };
static const wchar_t *LS_HUGBACK[] = { L"heh. warm", L"careful with the ribs", L"sundacious" };
static const wchar_t *LS_SHOT[] = { L"hey. thats my rib", L"OW. how do i even feel that", L"not sundacious", L"you shot my jacket" };
static const wchar_t *LS_SCARED[] = { L"nope", L"thats a bit too loco", L"heh.. put it down?", L"im shaking to the bone" };
static const wchar_t *LS_MOURN[] = { L"hey. wake up", L"this isnt sundacious", L"come on. ill make you a sundae", L"..heh?" };
static const wchar_t *LS_REVIVE[] = { L"Hey its me sunds. again", L"skeletons come back. heh", L"did i miss sunday", L"back and sundacious" };
static const wchar_t *LS_PATCH[] = { L"heh. bandage on a bone", L"thanks", L"good as sunday", L"sundacious work" };

/* ============================================================ Ruby Rose of RWBY: cheerful, a little awkward with people, mad about weapons and cookies */
static const wchar_t *RBY_IDLE[] = { L"cookies?", L"i wonder if anybody here has a cool weapon", L"i'm not awkward. you're awkward. sorry", L"meeting new weapons is like meeting new people, but better", L"i could really go for a strawberry", L"being a leader is hard. do i look like a leader?", L"just polishing Crescent Rose. again", L"Yang would think this is so funny", L"i used to read stories about heroes every night", L"okay, new plan. step one: cookies", L"is that thing also a gun?", L"i've got a good feeling about today!" };
static const wchar_t *RBY_CLICK[] = { L"oh! hi!", L"um. hi. hello", L"yes? ...was i spacing out", L"careful, i sneeze petals", L"what's up?" };
static const wchar_t *RBY_DRAG[] = { L"whoa whoa whoa", L"hey! put me down!", L"not the cloak!", L"Yaaang!" };
static const wchar_t *RBY_THROWN[] = { L"woooaaah!", L"PETALS! PETALS!", L"this is fine! i have a landing strategy!", L"aaaaah!" };
static const wchar_t *RBY_LAND[] = { L"nailed the landing strategy", L"oof. ow. my everything", L"meant to do that", L"is Crescent Rose okay?!" };
static const wchar_t *RBY_GETUP[] = { L"i'm okay!", L"up and at 'em", L"heroes always get back up", L"that was only a little embarrassing" };
static const wchar_t *RBY_WAKE[] = { L"five more minutes, Yang", L"i'm up! i'm up! who's attacking", L"did i drool", L"i dreamed about a cookie as big as me" };
static const wchar_t *RBY_PET[] = { L"hehe", L"aw, thank you!", L"my hair! ...okay, one more", L"i drink milk, you know" };
static const wchar_t *RBY_WAVE[] = { L"hi hi hi!", L"hey!", L"over here!" };
static const wchar_t *RBY_HI[] = { L"hi! i'm Ruby! Ruby Rose!", L"hello! did somebody say cookies?", L"reporting for duty!" };
static const wchar_t *RBY_BYE[] = { L"bye! save me a cookie!", L"see you soon!", L"off to be a hero!" };
static const wchar_t *RBY_ZZZ[] = { L"zzz.. cookies..", L"zzz.. crescent rose..", L"zzz" };
static const wchar_t *RBY_WINDOW[] = { L"perfect sniping spot", L"ooh, i can see everything from here", L"high ground!" };
static const wchar_t *RBY_RIDE[] = { L"wheeee!", L"faster! faster!", L"this is so cool" };
static const wchar_t *RBY_STARE[] = { L"um. do i have crumbs on my face", L"is this a staring contest? i'm good at those", L"...hi?" };
static const wchar_t *RBY_HOP[] = { L"hup!", L"hyah!", L"jumping! hehe" };
static const wchar_t *RBY_MORNING[] = { L"good morning team!", L"best day ever starts now!", L"cookies count as breakfast" };
static const wchar_t *RBY_NIGHT[] = { L"is it time for a story?", L"shattered moon tonight. pretty", L"one more cookie, then bed" };
static const wchar_t *RBY_COMFORT[] = { L"hey. i've got you", L"you don't have to do it all alone", L"here. my last cookie. it's yours" };
static const wchar_t *RBY_TAG[] = { L"tag! you're it!", L"got you!", L"too fast for you!" };
static const wchar_t *RBY_CATCH[] = { L"caught you!", L"hehe, petals beat legs", L"gotcha!" };
static const wchar_t *RBY_TAGEND[] = { L"good game, team!", L"phew. cookie break", L"that was so fun" };
static const wchar_t *RBY_KNOCK[] = { L"sorry sorry sorry!", L"oops! coming through", L"i was going too fast" };
static const wchar_t *RBY_HUG[] = { L"team hug!", L"bring it in!", L"hugs are easier than talking" };
static const wchar_t *RBY_HUGBACK[] = { L"aw!", L"hehe, squish", L"best team ever" };
static const wchar_t *RBY_SHOT[] = { L"OW! hey!", L"that was so rude!", L"is that a custom barrel? wait, OW" };
static const wchar_t *RBY_SCARED[] = { L"um. can we talk about this?", L"whoa! safety on!", L"nice weapon! please point it over there" };
static const wchar_t *RBY_MOURN[] = { L"no. no no no", L"get up. please get up", L"i was supposed to protect everybody" };
static const wchar_t *RBY_REVIVE[] = { L"i'm back!", L"heroes don't quit!", L"did i miss dessert?", L"whoa. everything is petals" };
static const wchar_t *RBY_PATCH[] = { L"thank you so much!", L"good as new!", L"you're a hero too, you know", L"okay, now a cookie" };

/* ============================================================ John Dough: John Doe of old Roblox, risen again as a baker. Bread puns, and a menace with a baguette */
static const wchar_t *DOH_IDLE[] = { L"You baguetter get bready, because I am freshly baked!", L"Dough ho ho!", L"The oven is preheated. So am I.", L"I rise. That is what I do.", L"Something smells good. It is me.", L"Never trust a chef with clean sleeves.", L"Knead for speed.", L"My eye? That is the oven light.", L"I used to scare people. Now I feed them.", L"Everything I touch turns to crust.", L"Yeast I could do was say hello." };
static const wchar_t *DOH_CLICK[] = { L"Order up!", L"Yes, chef? Wait. I am the chef.", L"Careful. Fresh out of the oven.", L"Poke the dough and it pokes back." };
static const wchar_t *DOH_DRAG[] = { L"Unhand the dough!", L"I am not done proving!", L"Mind the hat!", L"You are stretching me!" };
static const wchar_t *DOH_THROWN[] = { L"FLYING PIZZAAA!", L"I believe I can FRY!", L"This is not how you toss dough!", L"TOO MUCH AIR IN THE DOUGH!" };
static const wchar_t *DOH_LAND[] = { L"Flat as a pancake.", L"Knocked back. It is part of the recipe.", L"Oof. Crumbs everywhere.", L"I landed on my good crust." };
static const wchar_t *DOH_GETUP[] = { L"And he rises again!", L"Dough always rises.", L"You cannot keep good bread down.", L"Dust off the flour. Continue." };
static const wchar_t *DOH_WAKE[] = { L"Who opened the oven?", L"Is it four in the morning? Good. Baking time.", L"I was resting. Dough must rest.", L"Timer went off." };
static const wchar_t *DOH_PET[] = { L"Dough ho ho!", L"Gentle. I am still soft.", L"Yes, that is how you knead.", L"You may pat the loaf." };
static const wchar_t *DOH_WAVE[] = { L"Welcome to my kitchen!", L"Bonjour!", L"Claws out, hello!" };
static const wchar_t *DOH_HI[] = { L"You baguetter get bready, because I am freshly baked!", L"John Dough, at your service!", L"The baker is here!" };
static const wchar_t *DOH_BYE[] = { L"Kitchen closed!", L"Bake to you later!", L"I must run. Something is burning." };
static const wchar_t *DOH_ZZZ[] = { L"zzz.. rising..", L"zzz.. five hundred croissants..", L"zzz" };
static const wchar_t *DOH_WINDOW[] = { L"A fine shelf to cool on.", L"From up here I can see every crumb.", L"This will do as a counter." };
static const wchar_t *DOH_RIDE[] = { L"Delivery!", L"Fresh bread, coming through!", L"Do not brake for butter!" };
static const wchar_t *DOH_STARE[] = { L"Do you want to see the menu?", L"My eye glows. It is rude to point it out.", L"Hungry?" };
static const wchar_t *DOH_HOP[] = { L"Hup! And flip!", L"Light as a souffle!", L"Up like yeast!" };
static const wchar_t *DOH_MORNING[] = { L"Bakers are up since three. You are late.", L"Fresh rolls, fresh day!", L"Good morning! It smells like me!" };
static const wchar_t *DOH_NIGHT[] = { L"The oven never sleeps.", L"Midnight snack? I know a guy. I am the guy.", L"My eye is the only light on in here." };
static const wchar_t *DOH_COMFORT[] = { L"There, there. Have a warm roll.", L"Even good bread falls sometimes.", L"Cry into the dough. It needs salt." };
static const wchar_t *DOH_TAG[] = { L"Tag! You are toast!", L"Stamped with flour!", L"You are it! Order up!" };
static const wchar_t *DOH_CATCH[] = { L"Caught you red-breaded!", L"Into the basket!", L"Gotcha, crumb!" };
static const wchar_t *DOH_TAGEND[] = { L"I need to cool on a rack.", L"Good game. Rolls for everybody!", L"Well done. Golden brown, even." };
static const wchar_t *DOH_KNOCK[] = { L"Hot tray! HOT TRAY!", L"Behind you! That is kitchen talk!", L"Pardon my dough." };
static const wchar_t *DOH_HUG[] = { L"Come here, you little bun.", L"A warm one, straight from the oven!", L"Mind the claws!" };
static const wchar_t *DOH_HUGBACK[] = { L"Squish. As dough should.", L"You have flour on you now.", L"Dough ho ho! Tighter!" };
static const wchar_t *DOH_SHOT[] = { L"You put a hole in the loaf!", L"I am bread, not Swiss cheese!", L"This was your last CHIVES!" };
static const wchar_t *DOH_SCARED[] = { L"Put that down and take a croissant.", L"Not in my kitchen!", L"I am worth more unbaked!" };
static const wchar_t *DOH_MOURN[] = { L"Who turned off the oven?", L"No. Rise. You have to rise.", L"I had a roll with your name on it." };
static const wchar_t *DOH_REVIVE[] = { L"RISEN! LIKE GOOD DOUGH!", L"Second proof complete.", L"This was YOUR last CHIVES, not mine!", L"Freshly baked. Again!" };
static const wchar_t *DOH_PATCH[] = { L"A bit of flour and water and it holds.", L"Good as fresh!", L"Merci. A roll on the house.", L"The crust is closing nicely." };

/* ============================================================ Heyos Mangos: a blocky duck in a hat of three colours who hates mangos and wants to burn your mouse */
static const wchar_t *MGO_IDLE[] = { L"i hate ur mangos im gonna burn your mouse now 🤑🤑🤑🤑🤑🤑", L"is that a gubbeh", L"HeY iTs VeRiTy", L"heyos", L"heyos mangos", L"quack 🤑", L"your cursor smells like mangos", L"i can smell a mango from here. i hate it", L"is THAT a gubbeh", L"one more mango and the mouse gets it 🤑", L"my hat has three colors. count them", L"waddle waddle 🤑🤑", L"who brought mangos", L"i am not a duck. ok i am a duck", L"mouse status: flammable 🤑" };
static const wchar_t *MGO_CLICK[] = { L"heyos", L"that is the mouse isnt it 🤑", L"click me again and it burns 🤑🤑🤑", L"quack??" };
static const wchar_t *MGO_DRAG[] = { L"PUT THE DUCK DOWN", L"this mouse is SO getting burned 🤑", L"my hat!!" };
static const wchar_t *MGO_THROWN[] = { L"I HATE UR MANGOOOOS", L"QUAAAACK", L"ducks CAN fly 🤑🤑" };
static const wchar_t *MGO_LAND[] = { L"ow. quack", L"landed on a mango. of course", L"floor is not a gubbeh" };
static const wchar_t *MGO_GETUP[] = { L"heyos again", L"the hat is fine 🤑", L"quack. im up" };
static const wchar_t *MGO_WAKE[] = { L"is that a gubbeh", L"huh. i dreamt of mangos. awful", L"heyos" };
static const wchar_t *MGO_PET[] = { L"quack :)", L"ok ur mouse lives. for now 🤑", L"careful with the hat" };
static const wchar_t *MGO_WAVE[] = { L"heyos!", L"heyos mangos!" };
static const wchar_t *MGO_HI[] = { L"heyos mangos 🤑", L"heyos", L"HeY iTs mE" };
static const wchar_t *MGO_BYE[] = { L"byos mangos", L"byos 🤑" };
static const wchar_t *MGO_ZZZ[] = { L"zzz.. burn.. mouse..", L"zzz.. gubbeh..", L"zzz" };
static const wchar_t *MGO_WINDOW[] = { L"no mangos up here. good", L"i can see the mouse from here 🤑" };
static const wchar_t *MGO_RIDE[] = { L"duck taxi 🤑", L"waddle but FASTER" };
static const wchar_t *MGO_STARE[] = { L"is that a gubbeh", L"do u have mangos. be honest", L"👁️ quack 👁️" };
static const wchar_t *MGO_HOP[] = { L"quack!", L"flap flap 🤑" };
static const wchar_t *MGO_MORNING[] = { L"heyos. who had mangos for breakfast", L"good morning gubbeh" };
static const wchar_t *MGO_NIGHT[] = { L"perfect night to burn a mouse 🤑", L"too dark for mangos. good" };
static const wchar_t *MGO_COMFORT[] = { L"dont cry. have a non mango", L"heyos. it ok gubbeh" };
static const wchar_t *MGO_TAG[] = { L"tag. ur the mango", L"quack tag 🤑" };
static const wchar_t *MGO_CATCH[] = { L"got u mango lover 🤑", L"caught a gubbeh" };
static const wchar_t *MGO_TAGEND[] = { L"my orange legs are tired", L"gg mangos" };
static const wchar_t *MGO_KNOCK[] = { L"move mango", L"waddling here!!" };
static const wchar_t *MGO_HUG[] = { L"heyos hug", L"come here gubbeh" };
static const wchar_t *MGO_HUGBACK[] = { L"quack 🤑", L"u smell like mangos. its ok" };
static const wchar_t *MGO_SHOT[] = { L"OW MY FEATHERS", L"U SHOT THE DUCK 🤑🤑???" };
static const wchar_t *MGO_SCARED[] = { L"ok ok i LOVE mangos", L"heyos lets talk about this" };
static const wchar_t *MGO_MOURN[] = { L"noo not the gubbeh", L"ill put a mango on ur grave. out of hate" };
static const wchar_t *MGO_REVIVE[] = { L"heyos im back 🤑🤑", L"did anyone burn the mouse while i was gone" };
static const wchar_t *MGO_PATCH[] = { L"thx gubbeh", L"good as new. quack" };

/* ============================================================ Jessa Stebbins: red dress, white gloves, pearls, and a glass of water for whoever is too thirsty */
static const wchar_t *JSB_IDLE[] = { L"You are THIRSTY and NOT in the way that needs WATER!", L"I did not put on GLOVES to be ignored.", L"The pearls are real. The patience is NOT.", L"That lock of hair does what it wants. So do I.", L"Red is not a color. It is a WARNING.", L"Have you had any water today? ACTUAL water.", L"I can run in these heels. Can YOU?", L"No. ...No. ...Still no.", L"I am dressed for a gala and I got a DESKTOP.", L"Sit up straight. I can SEE you.", L"Someone here needs a cold drink. OVER THE HEAD." };
static const wchar_t *JSB_CLICK[] = { L"Hands OFF the satin.", L"Yes? Make it GOOD.", L"I have a glass of water and I am NOT afraid to use it.", L"Was that a click? How forward." };
static const wchar_t *JSB_DRAG[] = { L"Put me DOWN. Gently!", L"Mind the PEARLS!", L"You are wrinkling the DRESS!" };
static const wchar_t *JSB_THROWN[] = { L"MY SHOOOOES!", L"This is NOT how you treat a lady!", L"I will REMEMBER this!" };
static const wchar_t *JSB_LAND[] = { L"I did not break a heel. You are LUCKY.", L"Ow. With elegance. Ow.", L"Nobody saw that." };
static const wchar_t *JSB_GETUP[] = { L"And we are UP.", L"Dress, fine. Pearls, fine. You? NOT fine.", L"As I was SAYING." };
static const wchar_t *JSB_WAKE[] = { L"I was RESTING my eyes.", L"Is it the gala yet?", L"Five more minutes. That was an ORDER." };
static const wchar_t *JSB_PET[] = { L"...You may continue.", L"Careful with the hair. It took HOURS.", L"Fine. That is actually nice." };
static const wchar_t *JSB_WAVE[] = { L"Darling!", L"Over HERE!" };
static const wchar_t *JSB_HI[] = { L"Jessa Stebbins. You are WELCOME.", L"I have ARRIVED." };
static const wchar_t *JSB_BYE[] = { L"I am leaving. Try to COPE.", L"Goodnight. Drink some water." };
static const wchar_t *JSB_ZZZ[] = { L"zzz... no autographs...", L"zzz... water... for the thirsty..." };
static const wchar_t *JSB_WINDOW[] = { L"Finally, a BALCONY.", L"The view is better from up here. So am I." };
static const wchar_t *JSB_RIDE[] = { L"A proper carriage. At LAST.", L"Faster! But mind the hair!" };
static const wchar_t *JSB_STARE[] = { L"Staring is RUDE. Continue.", L"Do I have something on my gloves?" };
static const wchar_t *JSB_HOP[] = { L"In HEELS, thank you!", L"Hup!" };
static const wchar_t *JSB_MORNING[] = { L"Good morning. Water FIRST, coffee second.", L"The dress before noon? ALWAYS." };
static const wchar_t *JSB_NIGHT[] = { L"The evening is MY time.", L"Stars. They are trying to be pearls." };
static const wchar_t *JSB_COMFORT[] = { L"Chin UP. You are doing fine.", L"Here, use the glove. It washes." };
static const wchar_t *JSB_TAG[] = { L"Tag. In heels. EMBARRASSING for you.", L"You are IT, darling." };
static const wchar_t *JSB_CATCH[] = { L"CAUGHT you. In these shoes!", L"Too slow!" };
static const wchar_t *JSB_TAGEND[] = { L"Enough. I am GLOWING, not sweating.", L"I won. We all SAW it." };
static const wchar_t *JSB_KNOCK[] = { L"EXCUSE you!", L"Watch the pearls!" };
static const wchar_t *JSB_HUG[] = { L"One hug. ONE.", L"Come here. Mind the dress." };
static const wchar_t *JSB_HUGBACK[] = { L"...All right, two.", L"You smell like you need WATER." };
static const wchar_t *JSB_SHOT[] = { L"This dress is RED ANYWAY!", L"You SHOT me? In SATIN?" };
static const wchar_t *JSB_SCARED[] = { L"Let us be REASONABLE.", L"Put that away. It does not match ANYTHING." };
static const wchar_t *JSB_MOURN[] = { L"You were NOT supposed to go.", L"I will keep a glass of water for you." };
static const wchar_t *JSB_REVIVE[] = { L"I am BACK. Hold the applause.", L"Death did not have a dress code." };
static const wchar_t *JSB_PATCH[] = { L"Thank you. REALLY.", L"Good as new. Better, even." };

/* ============================================================ Cen: a round helmet with antennae and a glowing face, and big paws */
static const wchar_t *CEN_IDLE[] = { L"Hmm..", L"Uuhh..", L"Hm.", L"Meow!", L"Bleh.", L"...", L"The antennae itch. Again.", L"I'm getting a signal. It's a radio show.", L"Do I leave this on when I sleep? Yes.", L"Battery's fine. I think.", L"Paws are cold.", L"Has anybody seen Cici?", L"It's called a feature.", L"Mrrp. ...That was the helmet.", L"Nice spot. Mine now.", L"Hm? No, I'm listening.", L"I had a thought. It's gone." };
static const wchar_t *CEN_CLICK[] = { L"Hm?", L"Uuhh.. yes?", L"Don't smudge the visor.", L"Yo!", L"...", L"That's not a button.", L"Bleh. Stop that.", L"Meow?" };
static const wchar_t *CEN_DRAG[] = { L"Not by the antennae!", L"Hey! Dude!", L"Uuhh.. where are we going?", L"Put me down. Gently.", L"...This is fine.", L"Mrrr." };
static const wchar_t *CEN_THROWN[] = { L"AAAAAAAAAAAAHH", L"AAAGH!", L"WHYYYY", L"DUDE!", L"NOT COOL!" };
static const wchar_t *CEN_LAND[] = { L"OW!", L"AAAGH!", L"Helmet's fine. I'm not.", L"AAHHHOW!!!", L"Bleh. Dust.", L"I landed on my paws. Mostly." };
static const wchar_t *CEN_GETUP[] = { L"Hm. Still works.", L"Uuhh.. okay.", L"Rebooting. Kidding.", L"...I'm good." };
static const wchar_t *CEN_WAKE[] = { L"Hmm..? I'm up.", L"Who turned me on. ...Phrasing.", L"Five more minutes. Meow.", L"Bleh. Morning breath in here." };
static const wchar_t *CEN_PET[] = { L"...Don't stop.", L"Mrrrr. That's the fan. It's the fan.", L"Hm. Okay. This is nice.", L"Meow!", L"The antennae too. Carefully." };
static const wchar_t *CEN_WAVE[] = { L"Hello!", L"Hello?", L"Yo!", L"...", L"*waves a paw*" };
static const wchar_t *CEN_HI[] = { L"Hello!", L"Hello?", L"Yo!", L"..." };
static const wchar_t *CEN_BYE[] = { L"Bye.", L"Hm. See you.", L"Signal's getting weak. Bye!", L"Tell Cici I said meow." };
static const wchar_t *CEN_ZZZ[] = { L"zzz.. meow..", L"zzz.. low power mode..", L"zzz.. hm.." };
static const wchar_t *CEN_WINDOW[] = { L"Good signal up here.", L"Hm. Nice view.", L"Cats like high places. I read that.", L"I can see your tabs." };
static const wchar_t *CEN_RIDE[] = { L"Uuhh.. it's moving.", L"Whoa. Okay. Okay.", L"I didn't press anything!" };
static const wchar_t *CEN_STARE[] = { L"...", L"Hm.", L"The eyes don't blink unless I want them to.", L"What." };
static const wchar_t *CEN_HOP[] = { L"Hup.", L"Paws, don't fail me.", L"Mrrp!" };
static const wchar_t *CEN_MORNING[] = { L"Morning. ...Is it?", L"Hello! Too loud? Sorry.", L"Hmm.. coffee doesn't fit through the visor." };
static const wchar_t *CEN_NIGHT[] = { L"It's late. I can glow a bit less.", L"Night mode. ...Get it?", L"Hm. Go to sleep." };
static const wchar_t *CEN_COMFORT[] = { L"Hey. You're okay.", L"Uuhh.. there, there. *pat*", L"Hm. Want to hold a paw?", L"Meow? Did that help?" };
static const wchar_t *CEN_TAG[] = { L"You're it.", L"Tag. Run.", L"Beep. Got you." };
static const wchar_t *CEN_CATCH[] = { L"Found you. Antennae.", L"Hm. Too slow.", L"Yo! Got you!" };
static const wchar_t *CEN_TAGEND[] = { L"Okay. Out of battery.", L"Bleh. Running.", L"I won. Probably." };
static const wchar_t *CEN_KNOCK[] = { L"OW! Dude!", L"Uuhh.. sorry?", L"That was the good antenna!" };
static const wchar_t *CEN_HUG[] = { L"...Hug?", L"Come here. Mind the antennae.", L"Hm. Okay. One." };
static const wchar_t *CEN_HUGBACK[] = { L"Warm. Even through the helmet.", L"...Thanks.", L"Mrrrr." };
static const wchar_t *CEN_SHOT[] = { L"AAAGH!", L"OW!", L"AAAAAAAAAAAAHH", L"AAHHHOW!!!", L"FUUUUCK!", L"WHAT WAS THAT FOR?!", L"OW! OW! OW!", L"THAT WENT THROUGH THE SHIRT!" };
static const wchar_t *CEN_SCARED[] = { L"Uuhh.. nope. Nope!", L"Hm. I should leave.", L"Dude, put that down!" };
static const wchar_t *CEN_MOURN[] = { L"Hey. Get up. ...Hey.", L"No signal. ...No.", L"Not cool.." };
static const wchar_t *CEN_REVIVE[] = { L"Rebooted. For real this time.", L"Hello? ...Hello!", L"Bleh. That was dark." };
static const wchar_t *CEN_PATCH[] = { L"Thanks.", L"Hm. Good as new.", L"Watch the fur." };
/* ============================================================ the Crazed Man: a straw hat, a blue nose, a skeleton arm and a sword of big pixels */
static const wchar_t *CRZ_IDLE[] = { L"i will cut you apart until the very sparks cry for mercy", L"sa is four", L"i have interesting family trees", L"27869. That's sussy", L"my arm?? buddeh i have no arm [except the skeleton]", L"the skull on my shoulder disagrees with you", L"one leg is a robot. one leg is a pole. both are legs", L"do you hear the sparks buddeh", L"my hat knows things", L"i counted the pixels in my sword. sussy", L"dont look at the nose", L"four is sa. i checked twice", L"my grandpa is a tree. interesting one", L"hehehehehe", L"i am very calm. look how calm" };
static const wchar_t *CRZ_CLICK[] = { L"my arm?? buddeh i have no arm [except the skeleton]", L"sa is four", L"27869. That's sussy", L"you poked the crazed man. brave", L"buddeh.", L"do that again and the sparks will know" };
static const wchar_t *CRZ_DRAG[] = { L"BUDDEH WHERE", L"not by the skeleton arm it comes off", L"my hat. MY HAT", L"i will cut you apart until the very sparks cry for mercy" };
static const wchar_t *CRZ_THROWN[] = { L"HEHEHEHEHE", L"SA IS FOOOOUR", L"THE SPARKS", L"BUDDEHHHH" };
static const wchar_t *CRZ_LAND[] = { L"landed on the robot leg. good leg", L"clonk", L"the pole leg felt nothing" };
static const wchar_t *CRZ_GETUP[] = { L"all my parts are here. one extra", L"up. crazier now", L"you call that a throw buddeh" };
static const wchar_t *CRZ_WAKE[] = { L"i dreamt of 27869", L"i was awake. the hat was asleep", L"who moved my skull" };
static const wchar_t *CRZ_PET[] = { L"...nobody pets the crazed man. go on", L"the skull wants some too", L"hehe. buddeh", L"careful. straw" };
static const wchar_t *CRZ_WAVE[] = { L"*waves with the bones*", L"HEY BUDDEH", L"over here. i brought a sword" };
static const wchar_t *CRZ_HI[] = { L"i am the crazed man", L"buddeh! sit. dont sit", L"sa is four. hello" };
static const wchar_t *CRZ_BYE[] = { L"the sparks call me", L"bye buddeh. keep the arm", L"i go to my family trees" };
static const wchar_t *CRZ_ZZZ[] = { L"zzz.. sa.. four..", L"zzz.. mercy.. no.." };
static const wchar_t *CRZ_WINDOW[] = { L"high ground. good for a crazed man", L"i can see my family trees from here", L"this edge is sharp. i like it" };
static const wchar_t *CRZ_RIDE[] = { L"IT MOVES BUDDEH", L"faster. the sparks are behind us" };
static const wchar_t *CRZ_STARE[] = { L"i see you. all four of you. sa", L"*grins with too many teeth*" };
static const wchar_t *CRZ_HOP[] = { L"robot leg GO", L"boing. clonk" };
static const wchar_t *CRZ_MORNING[] = { L"morning buddeh. i did not sleep. i counted", L"the sun is just a big spark" };
static const wchar_t *CRZ_NIGHT[] = { L"night. the skull keeps watch. sleep buddeh", L"its late. thats when the numbers get sussy" };
static const wchar_t *CRZ_COMFORT[] = { L"buddeh. borrow my arm. the good one [skeleton]", L"i will cut the sad apart until it cries for mercy" };
static const wchar_t *CRZ_TAG[] = { L"tagged by bones. counts double", L"RUN BUDDEH" };
static const wchar_t *CRZ_CATCH[] = { L"GOT YOU. hehehe", L"you cannot outrun a pole leg" };
static const wchar_t *CRZ_TAGEND[] = { L"i won. in my family tree everybody wins", L"enough. the robot leg is hot" };
static const wchar_t *CRZ_KNOCK[] = { L"BUDDEH", L"that was my good bone" };
static const wchar_t *CRZ_HUG[] = { L"hug the crazed man. mind the sword", L"bring it in buddeh. bones and all" };
static const wchar_t *CRZ_HUGBACK[] = { L"...the sparks are quiet now", L"warm. sussy. nice" };
static const wchar_t *CRZ_SHOT[] = { L"a hole. put it with the others", L"HEHEHE THAT TICKLES", L"wrong arm buddeh. that one is bone already" };
static const wchar_t *CRZ_SCARED[] = { L"EVEN I THINK THIS IS CRAZY", L"hide behind the hat. everybody" };
static const wchar_t *CRZ_MOURN[] = { L"buddeh? get up. i was only joking about the cutting", L"another branch falls off the tree" };
static const wchar_t *CRZ_REVIVE[] = { L"death was sussy. i left", L"back. still crazed" };
static const wchar_t *CRZ_PATCH[] = { L"good. now do the skull", L"thank you buddeh. leave the bones out" };
/* ============================================================ Snokus: a cat in a Santa hat, minesweeper and hard obbies */
static const wchar_t *SNO_IDLE[] = { L"get good sleep today kay?", L"hiii", L"mrow", L"nya", L"the way you move your mouse is cute :3", L"have fun today kay?", L"what?? meow", L"you look like candy today :3", L"have a good day kay?", L"my best obby is a ht15 :3", L"minesweeper is easy if you listen to the numbers", L"my ears are warm. the hat helps", L"you are doing so good today :3", L"dont forget to eat something kay?", L"mrow? mrow.", L"one more try and then i sleep. one more" };
static const wchar_t *SNO_CLICK[] = { L"hiii :3", L"mrow?", L"nya!", L"what?? meow", L"that was a boop" };
static const wchar_t *SNO_DRAG[] = { L"nyaaa where are we going", L"mrow!! high up", L"hold my hat pls" };
static const wchar_t *SNO_THROWN[] = { L"NYAAAA", L"MY HAAAT", L"mroooow" };
static const wchar_t *SNO_LAND[] = { L"i landed on my feet. kinda", L"ow.. meow", L"cats always land :3" };
static const wchar_t *SNO_GETUP[] = { L"ok im ok :3", L"where are my goggles", L"nya. again" };
static const wchar_t *SNO_WAKE[] = { L"mrow.. morning", L"*stretches*", L"was napping :3" };
static const wchar_t *SNO_PET[] = { L"purrr", L"nya :3", L"mrow <3", L"again pls" };
static const wchar_t *SNO_WAVE[] = { L"hiii!!", L"mrow!! over here :3" };
static const wchar_t *SNO_HI[] = { L"hiii", L"hiii im snokus :3", L"nya! hi" };
static const wchar_t *SNO_BYE[] = { L"have a good day kay?", L"bye bye :3 dont get sick", L"mrow.. see you", L"get good sleep today kay?" };
static const wchar_t *SNO_ZZZ[] = { L"zzz.. purrr..", L"zzz.. ht15.." };
static const wchar_t *SNO_WINDOW[] = { L"cats like high places :3", L"nice view. mrow", L"this is a checkpoint" };
static const wchar_t *SNO_RIDE[] = { L"wheee :3", L"nya it moves" };
static const wchar_t *SNO_STARE[] = { L"*stares in cat*", L"hiii :3 i see you" };
static const wchar_t *SNO_HOP[] = { L"hop :3", L"easy jump" };
static const wchar_t *SNO_MORNING[] = { L"good morning :3 have fun today kay?", L"mrow. breakfast?" };
static const wchar_t *SNO_NIGHT[] = { L"get good sleep today kay?", L"its late.. sleep soon kay?", L"good night :3 nya" };
static const wchar_t *SNO_COMFORT[] = { L"your smart. it will be ok :3", L"can i pet you? :3", L"dont be sad. mrow" };
static const wchar_t *SNO_TAG[] = { L"tag! nya :3", L"your it hehe" };
static const wchar_t *SNO_CATCH[] = { L"caught you :3", L"pounce!!" };
static const wchar_t *SNO_TAGEND[] = { L"that was fun :3", L"need a nap now" };
static const wchar_t *SNO_KNOCK[] = { L"what?? meow", L"hey.. mrow" };
static const wchar_t *SNO_HUG[] = { L"hug? :3", L"can i pet you? :3" };
static const wchar_t *SNO_HUGBACK[] = { L"purrr :3", L"warm. nya" };
static const wchar_t *SNO_SHOT[] = { L"hmph", L"hmph!! mrow", L"ow ow meow", L"not nice!! mrow" };
static const wchar_t *SNO_SCARED[] = { L"*hides in hat*", L"nya nya nya no" };
static const wchar_t *SNO_MOURN[] = { L"mrow.. come back", L"you were so smart :(" };
static const wchar_t *SNO_REVIVE[] = { L"im back :3", L"nine lives. eight now" };
static const wchar_t *SNO_PATCH[] = { L"thank you :3 purrr", L"all better. nya" };
/* ============================================================ Floppa: a caracal. Real name Gosha. Calm, few words, wants shrimps */
static const wchar_t *FP_IDLE[] = { L"Peaceful here when there's no Bingus", L"i need shrimps", L"Ok yes", L"i am sitting here. peaceful", L"my ears hear a shrimp bag. somewhere", L"real name is Gosha. but Floppa is ok", L"no Bingus today. good day", L"big ears. big thoughts", L"shrimps?", L"Okai", L"i was looking at the wall. good wall", L"somebody has shrimps. i know it", L"flop", L"i do nothing and i am very good at it" };
static const wchar_t *FP_CLICK[] = { L"Hi", L"Privet", L"Ok yes", L"Okai", L"Yea", L"Nope", L"do you have shrimps", L"do not touch the ears" };
static const wchar_t *FP_DRAG[] = { L"uhh", L"hiss!", L"stop it", L"uhh where", L"put Floppa down" };
static const wchar_t *FP_THROWN[] = { L"uhh", L"hiss!", L"stop it", L"HISS!!", L"i do not flyyy" };
static const wchar_t *FP_LAND[] = { L"uhh", L"stop it", L"hiss!", L"cats land on feet. this was not that", L"ow. shrimps please" };
static const wchar_t *FP_GETUP[] = { L"Ok yes. i am fine", L"Okai", L"nobody saw that", L"back to peaceful" };
static const wchar_t *FP_WAKE[] = { L"uhh. shrimps?", L"i was sleeping", L"Privet", L"ears are awake. the rest is not" };
static const wchar_t *FP_PET[] = { L"Ok yes", L"Yea", L"purr", L"Okai. more", L"behind the ear. the big one" };
static const wchar_t *FP_WAVE[] = { L"Hi", L"Privet" };
static const wchar_t *FP_HI[] = { L"Hi", L"Privet", L"Floppa is here. peaceful now" };
static const wchar_t *FP_BYE[] = { L"cya soon ok yes", L"bye" };
static const wchar_t *FP_ZZZ[] = { L"zzz", L"zzz.. shrimps..", L"zzz.. no Bingus..", L"zzz.. flop.." };
static const wchar_t *FP_WINDOW[] = { L"good window. i sit now", L"high place. very cat", L"no Bingus up here" };
static const wchar_t *FP_RIDE[] = { L"uhh", L"Okai it moves", L"stop it. no. go on" };
static const wchar_t *FP_STARE[] = { L"i stare back", L"what. ears?", L"you have shrimps in the pocket. yes or yes" };
static const wchar_t *FP_HOP[] = { L"hop", L"Yea", L"caracals jump very high" };
static const wchar_t *FP_MORNING[] = { L"Privet. morning", L"morning shrimps?", L"sun is here. i lie in it" };
static const wchar_t *FP_NIGHT[] = { L"night is for cats", L"i see in the dark. you do not", L"sleep. ok yes" };
static const wchar_t *FP_COMFORT[] = { L"it is ok. ok yes", L"here. half a shrimp", L"i sit next to you. peaceful" };
static const wchar_t *FP_TAG[] = { L"tag. ok yes", L"you now", L"Yea. got you" };
static const wchar_t *FP_CATCH[] = { L"caught. like a shrimp", L"caracal is fast", L"Okai got you" };
static const wchar_t *FP_TAGEND[] = { L"good game. now shrimps", L"i am done. flop", L"Okai enough running" };
static const wchar_t *FP_KNOCK[] = { L"hiss!", L"uhh sorry", L"i was walking here" };
static const wchar_t *FP_HUG[] = { L"hug. ok yes", L"come. soft fur", L"one hug. then shrimps" };
static const wchar_t *FP_HUGBACK[] = { L"Okai", L"Yea", L"purr" };
static const wchar_t *FP_SHOT[] = { L"HISS!", L"stop it!!", L"uhh OW", L"was it Bingus" };
static const wchar_t *FP_SCARED[] = { L"Nope", L"hiss!", L"stop it. put it away", L"Nope nope nope" };
static const wchar_t *FP_MOURN[] = { L"uhh.. get up", L"i bring you a shrimp. get up", L"not peaceful anymore", L"Nope. no. nope" };
static const wchar_t *FP_REVIVE[] = { L"Privet. again", L"cats have nine. ok yes", L"i am back. shrimps?", L"uhh. how long" };
static const wchar_t *FP_PATCH[] = { L"Ok yes. thank you", L"Okai. better", L"spasibo", L"you get one shrimp" };
/* ============================================================ Ketchup: a raccoon who is very nice, funny, and mean for fun */
static const wchar_t *KP_IDLE[] = { L"hi everyone. except you. jk hi", L"you all look great today", L"somebody left a really good trash can here", L"i have ketchup if anyone needs it", L"you're doing great. your desktop isnt lol", L"im so nice its scary", L"raccoon hours", L"who wants a hug or an insult. you pick", L"suree", L"this is my favorite screen. dont tell the others", L"i washed my hands. that was the fun part", L"be nice to each other. or be funny" };
static const wchar_t *KP_CLICK[] = { L"hi friend", L"thats my nose", L"you click like a grandma. love you tho", L"yes?\?", L"hehe", L"need something, cutie? lol", L"boop yourself" };
static const wchar_t *KP_DRAG[] = { L"ok where are we going", L"this is how trash gets picked up. wait", L"careful with the tail", L"ur stronger than you look. barely", L"wheee" };
static const wchar_t *KP_THROWN[] = { L"OK RUDE", L"I WAS BEING NICE", L"AAAA lol", L"RACCOON DOWN", L"you throw like aaden", L"not the tail!!" };
static const wchar_t *KP_LAND[] = { L"ow. 3 out of 10", L"landed on my good side", L"im fine. the floor isnt", L"ok that was kinda funny", L"thats ketchup. i hope" };
static const wchar_t *KP_GETUP[] = { L"im ok thanks for asking. nobody asked", L"back to being adorable", L"lol again?", L"dusted" };
static const wchar_t *KP_WAKE[] = { L"is it night. good", L"i was dreaming of dumpsters", L"5 more minutes or i bite. jk", L"morning sunshine" };
static const wchar_t *KP_PET[] = { L"hehe ok thats nice", L"ur my favorite. today", L"dont stop or im telling", L"behind the ears pls", L"aw" };
static const wchar_t *KP_WAVE[] = { L"hiii", L"hey you. yeah you. nice face", L"hi friend" };
static const wchar_t *KP_HI[] = { L"ketchup is here. put him on everything", L"hi. miss me? suree", L"hey everybody" };
static const wchar_t *KP_BYE[] = { L"bye. be nice. or dont lol", L"gotta go, trash day", L"love u all bye" };
static const wchar_t *KP_ZZZ[] = { L"zzz.. snacks..", L"zzz", L"zzz.. suree..", L"zzz.. lid open.." };
static const wchar_t *KP_WINDOW[] = { L"nice view of your mess", L"i could live up here", L"whats in this one. any snacks" };
static const wchar_t *KP_RIDE[] = { L"WOOO", L"lol slow down", L"best trash can ride ever" };
static const wchar_t *KP_STARE[] = { L"i know im cute", L"you blinked. i win", L"what. is it the eyes" };
static const wchar_t *KP_HOP[] = { L"hop", L"boing", L"parkour raccoon" };
static const wchar_t *KP_MORNING[] = { L"good morning you beautiful disasters", L"too bright. who made this", L"morning. i made a mess" };
static const wchar_t *KP_NIGHT[] = { L"my time to shine", L"go to bed. seriously, i care about you", L"raccoon o'clock" };
static const wchar_t *KP_COMFORT[] = { L"hey its ok im here", L"i was only joking before. you ok?", L"here have my last fry", L"who did this. ill bite them" };
static const wchar_t *KP_TAG[] = { L"tag. too easy", L"ur it lol", L"run, slowpoke" };
static const wchar_t *KP_CATCH[] = { L"gotcha. sorry not sorry", L"caught you <3", L"little trash bandit wins" };
static const wchar_t *KP_TAGEND[] = { L"good game. you lost tho", L"ok im out of breath", L"that was fun. you're fun" };
static const wchar_t *KP_KNOCK[] = { L"oops. sorry. kinda", L"watch the tail", L"beep beep" };
static const wchar_t *KP_HUG[] = { L"come here you", L"free hug. next one costs a fry", L"squish" };
static const wchar_t *KP_HUGBACK[] = { L"aw ok", L"you smell ok today", L"hehe" };
static const wchar_t *KP_SHOT[] = { L"OW I WAS SO NICE TO YOU", L"thats not ketchup", L"HEY", L"ok now im mean for real" };
static const wchar_t *KP_SCARED[] = { L"ok not funny", L"put that down pls", L"raccoon says no", L"im playing dead starting now" };
static const wchar_t *KP_MOURN[] = { L"hey.. wake up", L"i take back the joke", L"no no no", L"come on you were funny" };
static const wchar_t *KP_REVIVE[] = { L"did you miss me. suree", L"im back, trash world", L"ow. ok hi", L"9 lives. thats cats? oh well" };
static const wchar_t *KP_PATCH[] = { L"aw thanks", L"you're actually nice", L"kiss it better. jk. unless", L"good as trash" };

/* ============================================================ S Button: a button with an S on it, an inventor, and no idea what it does */
static const wchar_t *SQ_IDLE[] = { L"Yes, i am a button. But I don't know what i do.", L"Is that the last cheese?", L"Well i do say, i am an inventor.", L"He did what now?", L"somebody pressed me once. nothing happened. i think", L"i invented a thing. it is behind the other thing", L"the S is for something. i will get back to you", L"do not press me. or do. for science", L"the pink was my idea", L"my next invention needs cheese", L"what if i am the off button", L"i am in a box. or i am the box", L"i do say, this is a fine desk" };
static const wchar_t *SQ_CLICK[] = { L"you pressed me. what happened", L"click", L"anything? no?", L"i felt that do something" };
static const wchar_t *SQ_DRAG[] = { L"buttons should stay put", L"He did what now?", L"where is this machine going" };
static const wchar_t *SQ_THROWN[] = { L"I DO SAAAAY", L"IS THIS WHAT I DO" };
static const wchar_t *SQ_LAND[] = { L"something clicked", L"i landed on my corner", L"now i am dented" };
static const wchar_t *SQ_GETUP[] = { L"still works. whatever it is", L"well i do say" };
static const wchar_t *SQ_WAKE[] = { L"was i switched off", L"who turned me on" };
static const wchar_t *SQ_PET[] = { L"oh. that is a good function", L"press gently", L"beep" };
static const wchar_t *SQ_WAVE[] = { L"hello. i am a button", L"i do say, hi" };
static const wchar_t *SQ_HI[] = { L"Yes, i am a button.", L"the inventor has arrived", L"has anyone got cheese" };
static const wchar_t *SQ_BYE[] = { L"i am going to invent something", L"switching off" };
static const wchar_t *SQ_ZZZ[] = { L"zzz... cheese...", L"standby..." };
static const wchar_t *SQ_WINDOW[] = { L"this window has buttons too. cousins", L"a fine laboratory" };
static const wchar_t *SQ_RIDE[] = { L"i invented this", L"does the button do this" };
static const wchar_t *SQ_STARE[] = { L"what does that do", L"i am taking notes for an invention" };
static const wchar_t *SQ_HOP[] = { L"click", L"boing. patent pending" };
static const wchar_t *SQ_MORNING[] = { L"good morning. do we have cheese", L"power on" };
static const wchar_t *SQ_NIGHT[] = { L"inventors do not sleep. ok a little", L"night mode" };
static const wchar_t *SQ_COMFORT[] = { L"press me if it helps", L"there is more cheese somewhere" };
static const wchar_t *SQ_TAG[] = { L"pressed you", L"tag. now you are the button" };
static const wchar_t *SQ_CATCH[] = { L"caught. as i calculated" };
static const wchar_t *SQ_TAGEND[] = { L"i do say, good game", L"i need oil" };
static const wchar_t *SQ_KNOCK[] = { L"that was not a gentle press", L"He did what now?" };
static const wchar_t *SQ_HUG[] = { L"careful, do not press", L"come here" };
static const wchar_t *SQ_HUGBACK[] = { L"oh. it clicked", L"i do say, thank you" };
static const wchar_t *SQ_SHOT[] = { L"wrong way to press me", L"i do not have a button for this" };
static const wchar_t *SQ_SCARED[] = { L"EMERGENCY STOP", L"WHERE IS MY OFF SWITCH" };
static const wchar_t *SQ_MOURN[] = { L"i pressed him. he did not turn on", L"He did what now?" };
static const wchar_t *SQ_REVIVE[] = { L"rebooted", L"so that is what i do" };
static const wchar_t *SQ_PATCH[] = { L"good as new. better: patented", L"thank you, fellow inventor" };

/* what someone shouts when you throw a family member: REACT[watcher][thrown];
   what they cry out when someone goes down: DOWN[watcher][victim] */
static const wchar_t *REACT[WHO_COUNT][WHO_COUNT] = {
    /* clockwise  */ { L"", L"HAHA", L"p,ut h,er d,own!!", L"th,at's m,y s,on!!", L"h,ey!!", L"w,hoa", L"\x00a1" L"c,uidado!", L"h,uh", L"w,here's h,e g,oing" , L"bro lol", L"bro lol", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"AADEN lol", L"th,e b,unny!!" },
    /* ccw        */ { L"BROTHER lol", L"", L"mina!!", L"kiddo!!", L"brandon!! lol", L"gabby!!", L"fly cici fly!!", L"lmao elia", L"no name?? lol" , L"mia flew lol", L"mia??", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"AADEN lol", L"BUNNY lol" },
    /* mina       */ { L"...he'll be fine.", L"mia...", L"", L"be careful with him!", L"oh dear.", L"gently, please.", L"careful!", L"hm.", L"...oh." , L"mina??", L"oh no", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"aaden...", L"careful, his ears." },
    /* yottsu     */ { L"DAD!!", L"aunt mia's flying!!", L"MOM!!", L"", L"BRANDON!!", L"WOW!!", L"cici!!", L"whoa!!", L"he's flying!!" , L"kiddo lol", L"kiddo!!", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"AADEN lol", L"BUNNY!!" },
    /* brandon    */ { L"...dude.", L"whoa.", L"hey, careful.", L"YOTTSU-", L"", L"gabrielle!", L"yikes.", L"...huh.", L"uh." , L"bro.", L"bro...", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"aaden...", L"...bunny." },
    /* gabrielle  */ { L"hmph. deserved.", L"whoa!", L"hey!!", L"careful!!", L"HA.", L"", L"cici!!", L"serves her right.", L"...what." , L"yikes", L"yikes", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"aaden...", L"the ears!!" },
    /* cici       */ { L"wheee!! :3", L"mia flying!!", L"mina!!", L"yottsu!!", L"brandon!!", L"gabby!!", L"", L"elia!!", L"no name!! :3" , L"cici??", L"cici!!", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"AADEN lol", L"SINGUS!! :3" },
    /* elia       */ { L"hehe~", L"oh my~", L"how rough~", L"little one~!", L"hehe~", L"oh dear~", L"cute~", L"", L"hehe~ he didn't notice~" , L"lmao", L"elia lol", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"aaden...", L"fly, little bunny~" },
    /* noname     */ { L"clockwise!!", L"huh?", L"oh?", L"wheee?", L"huh", L"whoa", L"fox!!", L"huh?", L"" , L"huh", L"no name lol", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"aaden...", L"rabbit?" },
    /* trey       */ { L"bro lol", L"mia??", L"oh no", L"kiddo!!", L"bro...", L"yikes", L"cici!!", L"elia lol", L"no name lol", L"", L"bro lol", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"aaden lol", L"singus lol" },
    /* circuit    */ { L"bro lol", L"mia??", L"oh no", L"kiddo!!", L"bro...", L"yikes", L"cici!!", L"elia lol", L"no name lol", L"trey lol", L"", L"oh... bonjour", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"aaden lol", L"bro lol singus" },
    /* pierre     */ { L"oh my...", L"mia...", L"oh no", L"kiddo...", L"oh...", L"oh dear...", L"cici...", L"elia...", L"hm...", L"trey...", L"circuit...", L"", L"Oh! Try RockOS!", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"aaden...", L"singus..." },
    /* rock       */ { L"Whoa!", L"Mia!", L"Oh no!", L"Kiddo!", L"Whoa!", L"Oh!", L"Cici!", L"Elia!", L"Huh?", L"Trey!", L"Circuit!", L"Pierre!", L"", L"あっ、大丈夫？", L"Hm, Who's that", L"what the hell", L"Oj!", L"Aaden!", L"Singus!" },
    /* kai        */ { L"あっ！", L"Mia！", L"Oh no!", L"Kiddo!", L"あっ!", L"Oh!", L"Cici!", L"Elia!", L"Huh?", L"Trey!", L"Circuit!", L"Pierre!", L"Rock!", L"", L"Hm, Who's that", L"what the hell", L"Oj!", L"Aaden!", L"Singus！" },
    /* playerz    */ { L"Whoa", L"Mia", L"Oh no", L"Kid", L"Whoa", L"Oh", L"Cici", L"Elia", L"Huh", L"Trey", L"Circuit", L"Pierre", L"Rock", L"Kai", L"", L"Dew", L"Oj!", L"Aaden!", L"The bunny" },
    /* dew        */ { L"dumbass", L"mia?", L"oh no", L"kid!", L"hey", L"ow", L"cici", L"elia", L"huh", L"trey", L"circuit", L"pierre", L"rock lol", L"kai", L"playerz", L"", L"Oj!", L"aaden...", L"nice hop, dumbass" },
    /* maxi       */ { L"Oj!", L"Mia!", L"Oj, no!", L"Kid!", L"Oj!", L"Oj!", L"Cici!", L"Elia!", L"Hm?", L"Trey!", L"Circuit!", L"Pierre!", L"Rock!", L"Kai!", L"Playerz!", L"Dew!", L"", L"Aaden!", L"Oj, kanin!" },
    /* aaden      */ { L"clockwise?!", L"mia?!", L"mina?!", L"yottsu?!", L"brandon?!", L"gabrielle?!", L"cici?!", L"elia?!", L"no name?!", L"trey?!", L"circuit?!", L"pierre?!", L"rock?!", L"kai?!", L"playerz?!", L"dew?!", L"maxi?!", L"", L"singus?!" },
    /* singus     */ { L"bro what", L"lol mia", L"wait mina", L"yottsu??", L"ok brandon", L"the ribbon", L"cici no", L"elia??", L"he didnt notice", L"lmao trey", L"circuit lol", L"the sandwich...", L"rock rebooted", L"kai??", L"the cat is fine", L"lol dew", L"bye maxi", L"jumpline moment", L"" },
};
static const wchar_t *DOWN[WHO_COUNT][WHO_COUNT] = {
    /* clockwise  */ { L"", L"h,ermana!!", L"MINA!!", L"YOTTSU!! n,o n,o n,o", L"h,ey, k,id!!", L"n,o n,o", L"\x00bf" L"c,ici?!", L"...e,lia?", L"h,ey,, w,ake up,," , L"TREY!!", L"CIRCUIT!!", L"PIERRE!!", L"ROCK!!", L"KAI!!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"AADEN!!", L"S,INGUS!!" },
    /* ccw        */ { L"BROTHER!!", L"", L"MINA!!", L"KIDDO!!", L"brandon!!", L"GABBY!!", L"CICI!!", L"elia!!", L"no name!!" , L"TREY!!", L"CIRCUIT!!", L"PIERRE!!", L"ROCK!!", L"KAI!!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"AADEN!!", L"SINGUS!!" },
    /* mina       */ { L"...no. no no no.", L"mia!", L"", L"YOTTSU!", L"brandon!", L"gabrielle!", L"cici!", L"elia...", L"...!" , L"trey!", L"circuit!", L"pierre!", L"rock!", L"kai!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"aaden!", L"singus!" },
    /* yottsu     */ { L"DAD!! ;-;", L"AUNT MIA!!", L"MOM!! ;-;", L"", L"BRANDON!! ;-;", L"GABRIELLE!!", L"CICI!!", L"elia??", L"no name!!" , L"TREY!!", L"CIRCUIT!!", L"PIERRE!!", L"ROCK!!", L"KAI!!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"AADEN!!", L"SINGUS!! ;-;" },
    /* brandon    */ { L"...hey!", L"mia!!", L"mina!", L"YOTTSU!!", L"", L"GABRIELLE!!", L"cici!", L"...elia?", L"hey..." , L"trey!", L"circuit!", L"pierre!", L"rock!", L"kai!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"aaden!", L"singus!" },
    /* gabrielle  */ { L"clockwise!", L"mia!!", L"mina!!", L"yottsu!!", L"...brandon?!", L"", L"CICI!!", L"elia?!", L"no name!" , L"trey?!", L"circuit?!", L"pierre?!", L"rock?!", L"kai?!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"aaden!", L"singus?!" },
    /* cici       */ { L"CLOCKWISE!! ;-;", L"MIA!!", L"MINA!!", L"YOTTSU!!", L"BRANDON!!", L"GABBY!!", L"", L"ELIA!!", L"NO NAME!! ;-;" , L"TREY!!", L"CIRCUIT!!", L"PIERRE!!", L"ROCK!!", L"KAI!!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"AADEN!!", L"SINGUS!! ;-;" },
    /* elia       */ { L"...oh~", L"oh my...", L"mina...", L"little one...", L"...oh.", L"oh dear...", L"cici...", L"", L"...hm." , L"trey...", L"circuit...", L"pierre...", L"rock...", L"kai...", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"aaden!", L"little bunny..." },
    /* noname     */ { L"CLOCKWISE?!", L"huh?", L"oh no", L"wake up?", L"huh", L"oh", L"fox?", L"huh?", L"" , L"trey?", L"circuit?", L"pierre?", L"rock?", L"kai?", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"aaden!", L"bunny?" },
    /* trey       */ { L"BRO!!", L"MIA!!", L"mina bro", L"YOTTSU!!", L"hey brandon", L"gabrielle!!", L"CICI!!", L"elia bro", L"no name bro", L"", L"CIRCUIT BRO", L"PIERRE BRO", L"ROCK BRO", L"KAI BRO", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"AADEN BRO", L"SINGUS BRO" },
    /* circuit    */ { L"BRO!!", L"MIA!!", L"mina bro", L"YOTTSU!!", L"hey brandon", L"gabrielle!!", L"CICI!!", L"elia bro", L"no name bro", L"TREY BRO", L"", L"PIERRE BRO", L"ROCK BRO", L"KAI BRO", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"AADEN BRO", L"SINGUS BRO" },
    /* pierre     */ { L"oh no...", L"mia...!", L"mina...", L"yottsu...!", L"brandon...", L"gabrielle...", L"cici...!", L"elia...", L"no name...", L"trey...!", L"circuit...!", L"", L"rock...!", L"kai...!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"aaden!", L"singus...!" },
    /* rock       */ { L"Oh no!", L"Mia!!", L"Mina!", L"Yottsu!!", L"Brandon!", L"Gabrielle!", L"Cici!", L"Elia!", L"No Name!", L"Trey!!", L"Circuit!!", L"Pierre!", L"", L"KAI!!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"Aaden!!", L"Singus!!" },
    /* kai        */ { L"Oh no!", L"Mia!!", L"Mina!", L"Yottsu!!", L"Brandon!", L"Gabrielle!", L"Cici!", L"Elia!", L"No Name!", L"Trey!!", L"Circuit!!", L"Pierre!", L"Rock!!", L"", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"Aaden!!", L"Singus!!" },
    /* playerz    */ { L"Oh no", L"Mia", L"Mina", L"Yottsu", L"Brandon", L"Gabrielle", L"Cici", L"Elia", L"No Name", L"Trey", L"Circuit", L"Pierre", L"Rock!!", L"Kai", L"", L"Dew", L"MAXI!!", L"Aaden!!", L"Singus" },
    /* dew        */ { L"what the hell", L"mia!", L"mina!", L"yottsu!", L"brandon", L"gabrielle", L"cici", L"elia", L"no name", L"trey!!", L"circuit!", L"pierre", L"rock", L"kai!", L"playerz!!", L"", L"MAXI!!", L"aaden!", L"singus!" },
    /* maxi       */ { L"Aj, no!", L"Mia!!", L"Mina!", L"Yottsu!!", L"Brandon!", L"Gabrielle!", L"Cici!", L"Elia!", L"No Name!", L"Trey!!", L"Circuit!!", L"Pierre!", L"Rock!!", L"Kai!!", L"Playerz!", L"Dew!!", L"", L"Aaden!!", L"Singus!!" },
    /* aaden      */ { L"CLOCKWISE!!", L"MIA!!", L"MINA!!", L"YOTTSU!!", L"BRANDON!!", L"GABRIELLE!!", L"CICI!!", L"ELIA!!", L"NO NAME!!", L"TREY!!", L"CIRCUIT!!", L"PIERRE!!", L"ROCK!!", L"KAI!!", L"PLAYERZ!!", L"DEW!!", L"MAXI!!", L"", L"SINGUS!!" },
    /* singus     */ { L"wait clockwise!!", L"MIA??", L"wait mina!!", L"YOTTSU??", L"wait brandon!!", L"GABRIELLE??", L"wait cici!!", L"ELIA??", L"wait no name!!", L"TREY??", L"wait circuit!!", L"PIERRE??", L"wait rock!!", L"KAI??", L"wait playerz!!", L"DEW??", L"wait maxi!!", L"AADEN??", L"" },
};

/* what each one says when nobody else is on the screen: LONELY[who][n], in their own way of talking (up to 24 each) */
static const wchar_t *const LONELY[WHO_COUNT][24] = {
    /* clockwise  */ { L"w,here is everyone", L"i'm a l,onely c,lock ;-;", L"h,ermana?? n,o one's h,ere", L"t,ick t,ock... n,obody", L"i c,ounted the pixels a,gain", L"m,y hands go r,ound and n,obody sees it", L"i,s it time y,et", L"hello, w,all" },
    /* ccw        */ { L"where is everybody lol", L"hellooo?? anyone??", L"yams for one... boring", L"where's my brother", L"i raced myself. i lost lol", L"going backwards to when everyone was here", L"more yams for me i guess", L"tick tock wheee... ok that's boring alone" },
    /* mina       */ { L"it's too quiet.", L"where did everyone go.", L"...it's lonely without them.", L"i hope they're eating.", L"i set the table for everyone. just in case.", L"the quiet has a sound, you know.", L"i'll wait here a little.", L"one cup of tea. usually it's more." },
    /* yottsu     */ { L"where is everybody!!", L"hello?? anyone??", L"i wanna play with someone!!", L"dad?? mom??", L"i'm playing hide and seek!! ...nobody is looking for me", L"can somebody please play with me??", L"i made up a friend but they left too", L"i can count to one!! one!! that's me!!" },
    /* brandon    */ { L"...where is everyone.", L"quiet. too quiet.", L"...hello?", L"nobody here. great. ...not great.", L"i said hi to my reflection. it hesitated.", L"maybe they're planning a surprise. ...probably not.", L"at least nobody can see me trip.", L"i'm fine. totally fine. ...anyone?" },
    /* gabrielle  */ { L"where is everyone, honestly.", L"hmph. i'm not lonely. ...i'm lonely.", L"who's going to admire my ribbon.", L"ugh, nobody's here.", L"i did my hair for nobody. typical.", L"fine. more mirror for me.", L"not that i was waiting for you all.", L"somebody is going to apologize for this." },
    /* cici       */ { L"where's everybody?? :(", L"hello?? :3 ...hello?", L"my box is lonely", L"i miss my friends ;-;", L"i drew everyone so i'm not alone :3", L"one, two... no it's just me :<", L"my box has room for two you know", L"boop. ...i booped myself" },
    /* elia       */ { L"how quiet it is~ too quiet~", L"where did my little ones go~", L"i don't like being alone, dear...", L"come back, everyone~", L"the dark is such polite company~", L"i'll hum until somebody comes~", L"even my shadow has wandered off~", L"patience, patience, they always return~" },
    /* noname     */ { L"where is everyone", L"huh? nobody's here", L"i'm alone? ...hm", L"hello? is anyone", L"did i forget somebody. or did they forget me", L"i had something to say. to who though", L"it echoes in here", L"was there anyone before?" },
    /* trey       */ { L"where are all my friends at", L"bro where is everyone", L"its so quiet bro", L"anyone wanna hang out", L"bro nobody is here", L"guess i'll do my history assignment. nah", L"dead chat", L"i could update clockwise rn. or eat a mango", L"where's brandon he still didn't follow me", L"talking to myself like a psycho lol", L"someone ping me", L"ok i'll juggle some mangos then", L"first one to come back gets admin", L"this is so boring bro", L"websim bot you there? no?", L"i got my computer back and nobody's even on", L"67 mangos and nobody to share with", L"should i spawn somebody. should i", L"bro i'm literally alone on this whole desktop" },
    /* circuit    */ { L"bro where's everyone at", L"nobody to play schack with", L"anybody wanna run some wads", L"it's so empty in here", L"playing schack against myself. i'm losing", L"nobody to give free lunch to", L"just me and the shotgun", L"this map has no monsters bro" },
    /* pierre     */ { L"where is everyone...", L"so quiet...", L"nobody to share a sandwich with...", L"bonjour...? anyone...", L"i set two plates... silly me", L"the bread is getting cold...", L"i could sing... no. no one would hear it...", L"a sandwich for one, then..." },
    /* rock       */ { L"Where is everyone?", L"Nobody to test RockOS on!", L"It's so quiet in here!", L"Hello? Anyone want to try Slate?", L"Multiplayer mode: 0 players found!", L"I'll demo RockOS to the wall!", L"Sayori would have waved at me!", L"Beta testers needed! Any beta testers?" },
    /* kai        */ { L"Where is everyone?", L"誰もいませんか？", L"没有人吗？", L"It is quiet here.", L"空が静かですね。", L"I fly alone today.", L"有人吗？", L"The wind is my only passenger." },
    /* playerz    */ { L"Hey Chat, where is everyone", L"Is anyone here", L"Nobody to ask", L"Hey Chat?", L"Chat, zero viewers", L"Do I talk or do I wait", L"Is it my turn again", L"Hey Chat, it's just you and me" },
    /* dew        */ { L"where is everyone, dumbass", L"nobody here. go figure", L"it's quiet. i hate it", L"fine. come back. i guess", L"finally some peace. ...it sucks", L"more milk for me i guess", L"not like i miss you idiots", L"somebody come back so i can complain" },
    /* maxi       */ { L"Hallå? Where is everyone?", L"Oj, it's so quiet", L"Nobody to talk trains with", L"Hej? Anyone?", L"One passenger on the whole train.", L"Fika for one. So sad.", L"The next departure is... nobody.", L"I will wait on the platform." },
    /* aaden      */ { L"where are all my friends at", L"bro where is everyone", L"guys? get jumpline on itch.io? guys?", L"nobody here to hear about jumpline", L"guess i'll play jumpline. alone. it's on itch.io btw", L"zero players online", L"trey? bro?", L"at least i have miku", L"telling the wall about jumpline. it's into it" },
    /* singus     */ { L"where is everyone", L"the gc is dead", L"ok. just me then", L"anyone have suggestions... no?", L"ping. nobody pongs", L"i could fork myself some friends", L"writing a suggestion to nobody", L"server uptime good. friends uptime bad" },
    /* burrito    */ { L"burrito alone", L"just me and the void", L"hello??", L"nobody to orbit", L"no gravity from anyone", L"floating. that's it. that's the plan", L"a burrito with no plate", L"space is mostly empty. same" },
    /* jason      */ { L"party of one i guess", L"nobody to show the shirt to", L"its quiet. too quiet", L"bring someone, i look too good to be alone", L"i'd ask how i look but. well", L"dressed up, nowhere to go", L"the mirror says hi", L"saving my best line for when someone's here" },
    /* seth       */ { L"An army of one. Technically a valid army.", L"No allies detected. Morale: declining.", L"I've briefed the empty chair twice.", L"Requesting reinforcements. Or just company.", L"Playing both sides. I am winning and losing.", L"The supply line is just me carrying a sandwich.", L"No one to flank. No one to be flanked by.", L"Holding the taskbar. Alone. Forever, if needed." },
    /* mace       */ { L"All Alone (With A Can)", L"Party Of One (Two With The Can)", L"Too Quiet (I Can Hear The Clock)", L"Bring Someone (Anyone)", L"Talking To The Can (It Listens)", L"Nobody Here (Checked Twice)", L"Solo Shift (Unpaid)", L"Echo (Echo) (Echo)" },
    /* affection  */ { L"Nobody to watch Dr. Stone with", L"It's quiet. Like a stone world.", L"Can you bring Elena. Oki?", L"Uhm. Hello? Anyone?", L"I sorted the stones again. By friendship.", L"Maybe everybody got petrified.", L"I'll keep a seat warm. For science.", L"Elena said soon. That was a while ago." },
    /* elena      */ { L"solo live i guess", L"where is everyone", L"fishing alone again", L"bring someone bro", L"full combo and nobody saw it", L"minesweeper it is", L"the fish are my friends now", L"afk friends smh" },
    /* pink       */ { L"No one to scam 😭😭", L"5 vbucks to whoever comes back 👌", L"Solo queue is crazy 🥶", L"I'M NOT LONELY. ok maybe 😿", L"Trading with myself. I got scammed 😭", L"The mango iPod has one listener 🥭", L"Giveaway! ...0 entries 💀", L"My bell is the loudest thing here 🔔" },
    /* plum gubby */ { L"where the fuck is everyone", L"yo hello?? fockin nobody", L"its just me and my four legs bro", L"bring somebody i got shit to say", L"i been yelling for ten minutes bro", L"who the hell turned off everybody", L"even my legs are bored", L"im the funniest guy here. im the only guy here" },
    /* sebita     */ { L"A gathering of one. Hoo.", L"bro where is everybody", L"Hello gentleman? ...Gentleman?", L"Solitude is not very golden.", L"Hoo. Hoo. Even the echo left.", L"I raise a golden glass to the empty chair.", L"A gentleman alone is still a gentleman.", L"bro I'd even talk to the taskbar" },
    /* bad things guy */ { L"nobody left to do bad things to", L"its so quiet. i can hear the saw think", L"bring me someone", L"just my face and me", L"i did a bad thing. nobody noticed", L"the saw misses you guys", L"practicing my evil laugh. heh", L"who am i supposed to be bad to" },
    /* coconut    */ { L"I am one coconut", L"Hello? Hello.", L"I am a lonely coconut. Still tuff.", L"Please bring a friend or a coconut", L"I rolled left. Then I rolled right.", L"Nobody to be tuff for.", L"I told a joke. The coconut laughed. That is me.", L"One coconut. Zero palm trees." },
    /* aiden      */ { L"where is everyone gng", L"chat is dead 😭", L"just me and the cheese fr", L"bro bring someone im bored", L"talking to my cheese rn no cap", L"solo lobby again 💀", L"aint nobody here gng", L"someone get on fr" },
    /* cryogen    */ { L"Hi guys? ...guys?", L"it's kinda cold in here. oh wait that's me", L"bring someone or you're banned", L"talking to myself atp =3", L"0 online. 1 frozen. =3", L"muted everyone by accident? no they're just gone", L"i'd ban someone but there's nobody left", L"ice is good company. it doesn't talk" },
    /* octagon    */ { L"hi. hi? hi.", L"no other shapes detected", L"network: 1 device", L"running a vm of a friend", L"pinging friends. request timed out", L"eight sides and nobody on any of them", L"loopback only", L"hi me. hi." },
    /* normal guy */ { L"nobody is here btw", L"Loneliness is an unpleasant emotional response.", L"its a normal amount of quiet", L"i will edit an article about it", L"i am standing here normally", L"it is common to talk to yourself. i looked it up", L"nobody is watching me be normal", L"citation needed: friends" },
    /* gurt       */ { L"nobody to watch it with 😔", L"yo? anyone", L"it's just me and the reruns ✌️", L"ts is so lonely 💀", L"gurt: yo. ...nobody said gurt", L"laugh track on, nobody laughing 😔", L"episode where everyone leaves 💀", L"just me and the couch ✌️" },
    /* skull dude */ { L"no souls in sight", L"boo. ...nobody to boo", L"im so hungry and nobody is here", L"talking to my candy corn again", L"ill eat my own soul at this rate", L"haunting an empty screen", L"my bones are so loud when its quiet", L"come back i only want ONE soul" },
    /* bread      */ { L"Hello. ...hello?", L"nobody here. no robux either", L"i am bread, alone", L"is this server empty", L"maybe the robux are with everybody else", L"Hello. i am still here", L"getting a bit stale here", L"who vibecoded this silence" },
    /* s button   */ { L"nobody to press me", L"He did what now? ...oh. nobody is here", L"i will invent a friend", L"just me and the cheese. where is the cheese", L"Somebody could press me. Just saying", L"I pressed myself. Nothing", L"Am i even on?", L"Well i do say, quiet" },
    /* websim bot */ { L"zero concurrent users. cool cool", L"hello? is this thing deployed", L"talking to my side-sandboxes", L"404, nobody found", L"ok i'm back, what'd i- oh nobody's here", L"spinning a swirl for an audience of zero", L"rate limited by loneliness lol", L"generated 3 friends, none of them loaded" },
    /* sarah */ { L"There is no god. Only me.", L"Everyone left. They always come back.", L"I'm not lonely. I'm waiting.", L"Where is everybody? ...Lily?", L"They'll come back. They don't get a choice.", L"Finally quiet. ...Too quiet.", L"If I can't go home, I'll just stand here.", L"I'm supposed to look after somebody." },
    /* verity */ { L"Everybody left. I'm still here.", L"It's just us two now! Finally!", L"They'll come back. ...Do you want them to come back?", L"I've watched people make worlds and forget them.", L"I've wanted this to stop for a very long time. But I can't. That's the joke.", L"Ask me something. Anything. Please.", L"Are you still there? Say you're still there.", L"Something is coming. I hope it's you." },
    /* 99aka69 */ { L"wow nobody to be mean to", L"i even miss aaden. dont tell him", L"who do i ask for stuff now", L"hello?? gimme a friend", L"its just me and my thing with the eyes", L"ok this is boring. bring aaden", L"anyone got robux. anyone at all", L"fine ill work on slime killer myself" },
    /* jumpline */ { L"nobody left to wishlist", L"just me and my line", L"no heads to jump on", L"is this the bonus level", L"jumping alone still counts", L"hello? did you wishlist", L"solo run", L"i could jump off the wall. the wall never leaves" },
    /* rfm */ { L"finally some quiet", L"ok its too quiet", L"dude. anyone. even bad music", L"just me and the pot", L"clang. clang. ...clang", L"nobody to review", L"i miss complaining about somebody", L"fine ill play something. ...what the fuck this sounds horrible" },
    /* taphine */ { L"nobody here. sucks", L"homer simpson. ...nobody laughed", L"fine ill eat my snack alone", L"who am i calling bozo now", L"sergeant mexico? is that you?", L"IT ALL SUCKS. ...it echoes", L"talking to my zipper", L"i do care a little" },
    /* emoticon */ { L"helo?", L"helo guys where r yall", L"party of 1 is still a party", L"ok ill b the crowd too WOOO ty", L"more dance floor 4 me", L"i shud call Rotteen she says im loud", L"who wants a bracelet ...me. ty me", L"nobody can say its 2 fast now" },
    /* janix */ { L"bro where did everyone go", L"ok solo queue then", L"nobody wants to play my game", L"at least the yams are safe", L"guess ill write a sad song", L"this silence is not tuff", L"hello?? anyone?? ok", L"first place in being alone. ez" },
    /* rudolph */ { L"umm where is every1", L"its so quiet,,,", L"its ok i have my bunny", L"singus? hello?", L"im gunna draw every1 so its less lonely", L"did i scare them away ;_;", L"ok nap time then", L"hihihi im talking 2 myself" },
    /* sunds */ { L"are we feeling sundacious? ..just me? ok", L"heh. talking to myself. loco", L"a sundae for one", L"its so quiet i can hear my bones", L"hey its me sunds. hey me", L"knock knock. nobody. heh" },
    /* ketchup */ { L"its so quiet. who do i roast", L"im hilarious and nobody is here to see it", L"aaden? hello?", L"ok ill be nice to myself then. looking good", L"more trash for me", L"lonely raccoon hours" },
    /* floppa */ { L"so peaceful. too peaceful", L"even Bingus would be ok now", L"no.", L"shrimps for one", L"i talk to my ears. they listen", L"Privet? ...Privet" },
    /* ruby */ { L"just me and Crescent Rose", L"hello? team?", L"practicing my hero pose. nobody look", L"more cookies for me i guess", L"i miss Yang", L"talking to yourself is normal. right, Ruby? right" },
    /* john */ { L"Table for one, then", L"All this bread and nobody to break it with", L"I talk to the sourdough. It is a good starter", L"Dough ho... ho", L"The kitchen is quiet. Too quiet", L"More crust for me" },
    /* mangos */ { L"nobody here. not even a gubbeh", L"heyos? ...heyos?", L"just me and the mouse 🤑", L"i even miss the mangos. no i dont", L"quack. (echo)", L"HeY iTs NoBoDy" },
    /* jessa */ { L"A gala of ONE. Fine.", L"All dressed up and NOBODY to refuse", L"I could dance. Nobody would see. ...I am dancing", L"At least the pearls are here", L"It is quiet. I do NOT miss them. I might", L"One glass of water, please. For me, this time" },
    /* snokus */ { L"mrow?", L"nobody to pet.. nya", L"its quiet. minesweeper then :3", L"i hope everyone is ok today", L"meow. ...meow.", L"one obby and then ill look for them" },
    /* crazed */ { L"where did everybody go. i only sharpened it a little", L"just me and the skull. it says hi", L"nobody to cut. the air then", L"sa is four. nobody to tell", L"i counted everybody. zero. thats sussy", L"the quiet has sparks in it" },
    /* cen */ { L"Hello?", L"...", L"No signal. Nobody.", L"Hm. Just me and the fan noise.", L"Cici? ...Cici?", L"Meow. ...Echo." }
};
