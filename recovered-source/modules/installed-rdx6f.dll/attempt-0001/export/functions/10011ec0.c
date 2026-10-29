/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011ec0 FUN_10011ec0
 * Signature and identifiers may be inferred. Body: 10011ec0-10012146
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10011ec0(void)

{
  char cVar1;
  char cVar2;
  uint *_Str1;
  DWORD DVar3;
  int iVar4;
  size_t sVar5;
  void *this;
  uint *_Source;
  int local_8;
  
  FUN_10009fed(0xc);
  DAT_10021f70 = 0xffffffff;
  DAT_10021f60 = 0xffffffff;
  DAT_100dedf0 = 0;
  _Str1 = (uint *)FUN_100126e5("TZ");
  if (_Str1 == (uint *)0x0) {
    FUN_1000a04e(0xc);
    DVar3 = GetTimeZoneInformation((LPTIME_ZONE_INFORMATION)&DAT_100dedf8);
    if (DVar3 == 0xffffffff) {
      return;
    }
    DAT_10021ecc = (void *)(DAT_100dedf8 * 0x3c);
    DAT_100dedf0 = 1;
    if (DAT_100dee3e != 0) {
      DAT_10021ecc = (void *)((int)DAT_10021ecc + DAT_100dee4c * 0x3c);
    }
    if ((DAT_100dee92 == 0) || (DAT_100deea0 == 0)) {
      DAT_10021ed0 = 0;
      _DAT_10021ed4 = 0;
    }
    else {
      DAT_10021ed0 = 1;
      _DAT_10021ed4 = (DAT_100deea0 - DAT_100dee4c) * 0x3c;
    }
    iVar4 = WideCharToMultiByte(DAT_100ded70,0x220,(LPCWSTR)&DAT_100dedfc,-1,PTR_DAT_10021f58,0x3f,
                                (LPCSTR)0x0,&local_8);
    if ((iVar4 == 0) || (local_8 != 0)) {
      *PTR_DAT_10021f58 = 0;
    }
    else {
      PTR_DAT_10021f58[0x3f] = 0;
    }
    iVar4 = WideCharToMultiByte(DAT_100ded70,0x220,(LPCWSTR)&DAT_100dee50,-1,PTR_DAT_10021f5c,0x3f,
                                (LPCSTR)0x0,&local_8);
    if ((iVar4 != 0) && (local_8 == 0)) {
      PTR_DAT_10021f5c[0x3f] = 0;
      return;
    }
LAB_10012131:
    *PTR_DAT_10021f5c = 0;
  }
  else {
    if (((char)*_Str1 != '\0') &&
       ((DAT_100deea4 == (uint *)0x0 ||
        (iVar4 = _strcmp((char *)_Str1,(char *)DAT_100deea4), iVar4 != 0)))) {
      FUN_100073e0((undefined *)DAT_100deea4);
      sVar5 = _strlen((char *)_Str1);
      DAT_100deea4 = _malloc(sVar5 + 1);
      if (DAT_100deea4 != (uint *)0x0) {
        FUN_1000b6f0(DAT_100deea4,_Str1);
        FUN_1000a04e(0xc);
        _strncpy(PTR_DAT_10021f58,(char *)_Str1,3);
        _Source = (uint *)((int)_Str1 + 3);
        PTR_DAT_10021f58[3] = 0;
        cVar1 = *(char *)_Source;
        if (cVar1 == '-') {
          _Source = _Str1 + 1;
        }
        iVar4 = FUN_10011c21(this,(byte *)_Source);
        DAT_10021ecc = (void *)(iVar4 * 0xe10);
        for (; (cVar2 = (char)*_Source, cVar2 == '+' || (('/' < cVar2 && (cVar2 < ':'))));
            _Source = (uint *)((int)_Source + 1)) {
        }
        if ((char)*_Source == ':') {
          _Source = (uint *)((int)_Source + 1);
          iVar4 = FUN_10011c21(DAT_10021ecc,(byte *)_Source);
          DAT_10021ecc = (void *)((int)DAT_10021ecc + iVar4 * 0x3c);
          for (; ('/' < (char)*_Source && ((char)*_Source < ':'));
              _Source = (uint *)((int)_Source + 1)) {
          }
          if ((char)*_Source == ':') {
            _Source = (uint *)((int)_Source + 1);
            iVar4 = FUN_10011c21(DAT_10021ecc,(byte *)_Source);
            DAT_10021ecc = (void *)((int)DAT_10021ecc + iVar4);
            for (; ('/' < (char)*_Source && ((char)*_Source < ':'));
                _Source = (uint *)((int)_Source + 1)) {
            }
          }
        }
        if (cVar1 == '-') {
          DAT_10021ecc = (void *)-(int)DAT_10021ecc;
        }
        DAT_10021ed0 = (int)(char)*_Source;
        if (DAT_10021ed0 != 0) {
          _strncpy(PTR_DAT_10021f5c,(char *)_Source,3);
          PTR_DAT_10021f5c[3] = 0;
          return;
        }
        goto LAB_10012131;
      }
    }
    FUN_1000a04e(0xc);
  }
  return;
}

