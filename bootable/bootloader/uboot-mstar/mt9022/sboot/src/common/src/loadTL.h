#include <TL_VERSION.h>
#define SIGNATURE_LEN                (256)
#define IV_LEN                       (16)

typedef struct
{
#if (TL_FORMATVER==0 || TL_FORMATVER==1)
    unsigned char magicID[4];        //4 bytes of magic ID (ex:TEELoader=TLDR,REELoader=RLDR,CKB=CKBK...)
    unsigned int cusVer;          //Customer version number, used for anti-rollback check
    unsigned int fmtVer;         //Format version
    unsigned int cryptMode;      //SHA256/AES128 or SHA384/AES256
    unsigned int body_size;       //Size of body (excluding signature)
    unsigned int dbgLv;          //debug level
    unsigned int addOpt;         //Additional options
    unsigned int loadAddrL;        //Load DRAM address low
    unsigned int loadAddrH;        //Load DRAM address high
    unsigned int runAddrOffset;    //Offset btw. entry addr. and load addr.
    unsigned int argAddrL;        //Argument address low, which is a share memory area between 2 binaries
    unsigned int argAddrH;        //Argument address high, which is a share memory area between 2 binaries
    unsigned int secureRangeAddrL; //Secure range starting address low
    unsigned int secureRangeAddrH; //Secure range starting address high
    unsigned int secureRangeSize; //Size of the secure range
    unsigned char AdditionalVer1[16];//Additional version info
    unsigned char reserved[148];
    unsigned char AdditionalKey1[32]; //AES256 key for TEELoader decryption
#elif (TL_FORMATVER==2)
    unsigned char AdditionalVer[TL_ADDVERLEN];//Additional version info
    unsigned char randomIV[16];     //Random IV
    unsigned char magicID[4];        //4 bytes of magic ID (ex:TEELoader=TLDR,REELoader=RLDR,CKB=CKBK...)
    unsigned int cusVer;          //Customer version number, used for anti-rollback check
    unsigned int fmtVer;         //Format version
    unsigned int cryptMode;      //SHA256/AES128 or SHA384/AES256
    unsigned int body_size;       //Size of body (excluding signature)
    unsigned int dbgLv;          //debug level
    unsigned int addOpt;         //Additional options
    unsigned int loadAddrL;        //Load DRAM address low
    unsigned int loadAddrH;        //Load DRAM address high
    unsigned int runAddrOffset;    //Offset btw. entry addr. and load addr.
    unsigned int argAddrL;        //Argument address low, which is a share memory area between 2 binaries
    unsigned int argAddrH;        //Argument address high, which is a share memory area between 2 binaries
    unsigned int secureRangeAddrL; //Secure range starting address low
    unsigned int secureRangeAddrH; //Secure range starting address high
    unsigned int secureRangeSize; //Size of the secure range
    unsigned char reserved[148];
    unsigned char AdditionalKey1[32]; //AES256 key for TEELoader decryption
#else
    #error "TL VERSION Not support"
#endif
}ST_HEADER; //Total 256 bytes

typedef struct
{
    ST_HEADER header;
    unsigned char charSignature[256];//signature of header
}ST_HEADER_t; //Total 512 bytes
