/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012314 FUN_10012314
 * Signature and identifiers may be inferred. Body: 10012314-10012453
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl
FUN_10012314(int param_1,int param_2,uint param_3,int param_4,int param_5,int param_6,int param_7,
            int param_8,int param_9,int param_10,int param_11)

{
  int iVar1;
  int iVar2;
  
  if (param_2 == 1) {
    if ((param_3 & 3) == 0) {
      iVar1 = *(int *)(&DAT_10021f7c + param_4 * 4);
    }
    else {
      iVar1 = *(int *)(&DAT_10021fb0 + param_4 * 4);
    }
    iVar2 = (int)(param_3 * 0x16d + -0x63db + iVar1 + 1 + ((int)(param_3 - 1) >> 2)) % 7;
    if (param_6 < iVar2) {
      iVar1 = iVar1 + 1 + (param_5 * 7 - iVar2) + param_6;
    }
    else {
      iVar1 = iVar1 + -6 + (param_5 * 7 - iVar2) + param_6;
    }
    if (param_5 == 5) {
      if ((param_3 & 3) == 0) {
        iVar2 = *(int *)(&DAT_10021f80 + param_4 * 4);
      }
      else {
        iVar2 = *(int *)(&DAT_10021fb4 + param_4 * 4);
      }
      if (iVar2 < iVar1) {
        iVar1 = iVar1 + -7;
      }
    }
  }
  else {
    if ((param_3 & 3) == 0) {
      iVar1 = *(int *)(&DAT_10021f7c + param_4 * 4);
    }
    else {
      iVar1 = *(int *)(&DAT_10021fb0 + param_4 * 4);
    }
    iVar1 = iVar1 + param_7;
  }
  if (param_1 == 1) {
    DAT_10021f60 = param_3;
    DAT_10021f68 = ((param_8 * 0x3c + param_9) * 0x3c + param_10) * 1000 + param_11;
    DAT_10021f64 = iVar1;
  }
  else {
    DAT_10021f78 = ((param_8 * 0x3c + param_9) * 0x3c + _DAT_10021ed4 + param_10) * 1000 + param_11;
    if (DAT_10021f78 < 0) {
      DAT_10021f78 = DAT_10021f78 + 86400000;
      DAT_10021f74 = iVar1 + -1;
    }
    else {
      DAT_10021f74 = iVar1;
      if (86399999 < DAT_10021f78) {
        DAT_10021f78 = DAT_10021f78 + -86400000;
        DAT_10021f74 = iVar1 + 1;
      }
    }
    DAT_10021f70 = param_3;
  }
  return;
}

