/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004603e0 FUN_004603e0
 * Signature and identifiers may be inferred. Body: 004603e0-00460527
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004603e0(int param_1,int param_2)

{
  int iVar1;
  float *pfVar2;
  undefined4 local_24;
  float local_20;
  undefined4 local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  _DAT_00566b8c = DAT_00578d28 + 50.0;
  local_24 = DAT_00578d24;
  _DAT_00566b88 = DAT_00578d24;
  local_1c = DAT_00578d2c;
  _DAT_00566b90 = DAT_00578d2c;
  if (param_2 != 0) {
    pfVar2 = (float *)(param_1 + 0xc);
    local_20 = _DAT_00566b8c;
    do {
      if ((((pfVar2[0x1d] != 0.0) && (((uint)pfVar2[10] & 0x8600) != 0)) && (-1 < (int)pfVar2[0x18])
          ) && ((uint)(DAT_00557d3c + -0x3e) < (uint)pfVar2[0x18])) {
        local_18 = (pfVar2[1] - pfVar2[-2]) * 0.5;
        local_14 = (pfVar2[2] - pfVar2[-1]) * 0.5;
        local_10 = (pfVar2[3] - *pfVar2) * 0.5;
        local_c = pfVar2[-2] - local_18;
        local_8 = pfVar2[-1] - local_14;
        local_4 = *pfVar2 - local_10;
        local_18 = local_18 + pfVar2[1];
        local_14 = local_14 + pfVar2[2];
        local_10 = local_10 + pfVar2[3];
        iVar1 = thunk_FUN_004a61d0(&local_24,&local_c,&local_18);
        if (iVar1 != 0) {
          thunk_FUN_00463690(0x8000,pfVar2[0x1d],0);
        }
      }
      pfVar2 = pfVar2 + 0x80;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

