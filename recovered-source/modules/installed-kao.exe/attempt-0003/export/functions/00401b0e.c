/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b0e thunk_FUN_0046d050
 * Signature and identifiers may be inferred. Body: 00401b0e-00401b12
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool thunk_FUN_0046d050(undefined4 *param_1,float *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  if (DAT_0055b07c == 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    *param_2 = 0.0;
    return false;
  }
  if (DAT_00578d78 != 0) {
    *param_1 = DAT_00578d38;
    param_1[1] = _DAT_00524834 + DAT_00578d3c;
    param_1[2] = DAT_00578d40;
    *param_2 = _DAT_005248f8 + DAT_00578d3c;
    return true;
  }
  *param_1 = DAT_00578d24;
  if ((DAT_00565fb8 == 0) || (DAT_00566a7c - _DAT_004daadc <= DAT_00578d28)) {
    param_1[1] = DAT_00578d28 + _DAT_00524834;
    *param_2 = DAT_00578d28 + _DAT_005248f8;
  }
  else {
    param_1[1] = (DAT_00566a7c - _DAT_004daadc) + _DAT_00524834;
    *param_2 = (DAT_00566a7c - _DAT_004daadc) + _DAT_005248f8;
  }
  param_1[2] = DAT_00578d2c;
  if (DAT_00578e10 != 0) {
    return false;
  }
  iVar2 = DAT_0063575c;
  if ((DAT_00566c7c == 0) && (uVar4 = 0, DAT_00635758 != 0)) {
    iVar3 = 0;
    do {
      if (((*(byte *)(iVar3 + 0x40 + iVar2) & 0x40) != 0) &&
         (iVar1 = thunk_FUN_004a61d0(&DAT_00578d24,iVar3 + 0x20 + iVar2,iVar3 + 0x2c + iVar2),
         iVar2 = DAT_0063575c, iVar1 != 0)) {
        DAT_00578e10 = 1;
        thunk_FUN_0042ebd0(s_kill_004dc5c0);
        return false;
      }
      uVar4 = uVar4 + 1;
      iVar3 = iVar3 + 0x4c;
    } while (uVar4 < DAT_00635758);
  }
  if ((DAT_00578e14 == 0) && (uVar4 = 0, DAT_00635758 != 0)) {
    iVar3 = 0;
    do {
      if (((*(uint *)(iVar3 + 0x40 + iVar2) & 0x200) != 0) &&
         (iVar1 = thunk_FUN_004a6260(&DAT_00578d24,iVar3 + 0x20 + iVar2,iVar3 + 0x2c + iVar2),
         iVar2 = DAT_0063575c, iVar1 != 0)) {
        DAT_00578e14 = 1;
        thunk_FUN_0042ebd0(s_kill2_004dc5b8);
        return false;
      }
      uVar4 = uVar4 + 1;
      iVar3 = iVar3 + 0x4c;
    } while (uVar4 < DAT_00635758);
  }
  if ((DAT_00566c7c == 0) && ((DAT_005660a4 == DAT_00566b68 || (DAT_005660ac == DAT_00566b68)))) {
    return false;
  }
  return DAT_00578d84 == 0;
}

