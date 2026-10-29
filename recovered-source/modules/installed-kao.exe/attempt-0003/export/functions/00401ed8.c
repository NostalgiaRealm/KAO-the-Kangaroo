/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ed8 thunk_FUN_00426920
 * Signature and identifiers may be inferred. Body: 00401ed8-00401edc
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00426920(char *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  if (DAT_00524860 == 0) {
    thunk_FUN_0042ec60(s_No_camera_path__004cf808);
  }
  if (param_1 == (char *)0x0) {
    DAT_00524838 = DAT_0052483c;
  }
  else {
    uVar3 = 0;
    DAT_00524838 = 0;
    if (DAT_00524860 != 0) {
      iVar2 = 0;
      do {
        iVar1 = __strcmpi((char *)(DAT_0052483c + iVar2),param_1);
        if (iVar1 == 0) {
          DAT_00524838 = iVar2 + DAT_0052483c;
        }
        uVar3 = uVar3 + 1;
        iVar2 = iVar2 + 0x84;
      } while (uVar3 < DAT_00524860);
      if (DAT_00524838 != 0) goto LAB_004269b1;
    }
    thunk_FUN_0042ec60(s_No_such_camera___s___004cf7ec);
  }
LAB_004269b1:
  thunk_FUN_00450fd0(DAT_00524838 + 0x40,&DAT_00524850,0x3f000000);
  _DAT_005248a0 = DAT_00524850 - DAT_00578d24;
  _DAT_005248a4 = 0;
  DAT_0052490c = 0x3dcccccd;
  _DAT_005248a8 = DAT_00524858 - DAT_00578d2c;
  _DAT_00524894 = SQRT(_DAT_005248a0 * _DAT_005248a0 + _DAT_005248a8 * _DAT_005248a8);
  return;
}

