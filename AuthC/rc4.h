
#ifndef _RC4_H_
#define _RC4_H_

typedef unsigned int UINT;

#define S_BOX_LENGTH 256

typedef UINT s_box[S_BOX_LENGTH];

#ifdef __cplusplus
extern "C" { 
#endif//__cplusplus

void RC4Init(s_box box,unsigned char* key,unsigned int length);
void RC4Crypt(s_box box,unsigned char* data,unsigned int length);

#ifdef __cplusplus
}
#endif//__cplusplus

/*Usage：
        s_box box;
        unsigned char data[DATA_LENGTH];
        unsigned char key[KEY_LENGTH];
Encrypt: 

        RC4Init(box,key,KEY_LENGTH);
        RC4Crypt(box,data,DATA_LENGTH);
Decrypt:

        RC4Init(box,key,KEY_LENGTH);
        RC4Crypt(box,data,DATA_LENGTH);
*/
#endif//_RC4_H_

 
