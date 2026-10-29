/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00423310 FUN_00423310
 * Signature and identifiers may be inferred. Body: 00423310-00423471
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00423310(int param_1,int param_2,int param_3,int param_4,float *param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_10;
  float local_c;
  float local_8;
  float local_4;
  
  local_10 = 0;
  if (0 < param_2) {
    local_c = DAT_00523944 + *param_5;
    local_8 = DAT_00523948 + param_5[1];
    iVar1 = 0;
    local_4 = DAT_0052394c + param_5[2];
    iVar3 = param_1;
    if (0 < param_2) {
      do {
        iVar1 = iVar1 + 1;
        iVar2 = thunk_FUN_00422c00(iVar3,param_1 + (iVar1 % param_2) * 0xc,&local_c,DAT_004cf658);
        if (iVar2 != 0) {
          local_10 = 1;
        }
        iVar3 = iVar3 + 0xc;
      } while (iVar1 < param_2);
    }
  }
  if (0 < param_4) {
    local_c = DAT_00523944 + *param_5;
    iVar1 = 0;
    local_8 = DAT_00523948 + _DAT_004cf664 + param_5[1];
    local_4 = DAT_0052394c + param_5[2];
    iVar3 = param_3;
    if (0 < param_4) {
      do {
        iVar1 = iVar1 + 1;
        iVar2 = thunk_FUN_00422dc0(iVar3,param_3 + (iVar1 % param_4) * 0xc,&local_c,DAT_004cf658,
                                   _DAT_004cf660 - _DAT_004cf664);
        if (iVar2 != 0) {
          local_10 = 1;
        }
        iVar3 = iVar3 + 0xc;
      } while (iVar1 < param_4);
      return local_10;
    }
  }
  return local_10;
}

