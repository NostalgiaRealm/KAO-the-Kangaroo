/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040231a thunk_FUN_00465970
 * Signature and identifiers may be inferred. Body: 0040231a-0040231e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00465970(byte *param_1,int param_2)

{
  int iVar1;
  float *pfVar2;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  fStack_30 = DAT_00578d24 - (float)(&DAT_00628c7c)[DAT_00578d1c._2_2_ >> 3] * 20.0;
  fStack_2c = DAT_00578d28 + 64.0;
  fStack_28 = DAT_00578d2c - (float)(&DAT_0062ac7c)[DAT_00578d1c._2_2_ >> 3] * 20.0;
  fStack_24 = _DAT_00578d8c + 10.0;
  fStack_20 = _DAT_00578d8c + 30.0;
  if (param_2 != 0) {
    pfVar2 = (float *)(param_1 + 0xc);
    fStack_1c = fStack_24;
    do {
      fStack_c = pfVar2[-2] - fStack_24;
      fStack_8 = pfVar2[-1] - fStack_20;
      fStack_4 = *pfVar2 - fStack_1c;
      fStack_18 = fStack_24 + pfVar2[1];
      fStack_14 = fStack_20 + pfVar2[2];
      fStack_10 = fStack_1c + pfVar2[3];
      iVar1 = thunk_FUN_004a61d0(&fStack_30,&fStack_c,&fStack_18);
      if (iVar1 != 0) {
        if (((((uint)pfVar2[10] & 0x200) != 0) && ((*param_1 & 1) == 0)) && ((int)pfVar2[0x18] < 0))
        {
          thunk_FUN_004ab700(param_1,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0x200,1);
        }
        pfVar2[0x1e] = 1.4013e-45;
      }
      param_1 = param_1 + 0x200;
      pfVar2 = pfVar2 + 0x80;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

