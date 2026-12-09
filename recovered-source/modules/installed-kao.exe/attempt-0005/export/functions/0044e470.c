/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044e470 reviewed_ilt_target_0044e470
 * Signature and identifiers may be inferred. Body: 0044e470-0044e551
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_0044e470(void)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int *apiStack_54 [9];
  byte abStack_30 [36];
  int iStack_c;
  
  if (DAT_0055a7e4 == (int *)0x0) {
    return 1;
  }
  apiStack_54[0] = DAT_0055a7e4;
  iVar1 = (**(code **)(*DAT_0055a7e4 + 100))();
  if (iVar1 != 0) {
    return 0;
  }
  uVar3 = 0x50;
  piVar2 = DAT_0055a7e4;
  iVar1 = (**(code **)(*DAT_0055a7e4 + 0x24))(DAT_0055a7e4,0x50,apiStack_54);
  if (iVar1 == 0) {
    iVar1 = 0;
    DAT_0055a7c8 = piVar2;
    DAT_0055a7cc = uVar3;
    do {
      if ((abStack_30[iVar1] & 0x80) != 0) {
        *(undefined1 *)(iVar1 + 0x104 + iStack_c) = 1;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x10);
    return 1;
  }
  if (iVar1 == -0x7ff8ffe2) {
    if (DAT_0063551c == 0) {
      if (DAT_0055a7e4 != (int *)0x0) {
        (**(code **)(*DAT_0055a7e4 + 0x20))(DAT_0055a7e4);
      }
      if (DAT_0055a7dc != (int *)0x0) {
        (**(code **)(*DAT_0055a7dc + 0x20))(DAT_0055a7dc);
      }
      if (DAT_0055a7e0 != (int *)0x0) {
        (**(code **)(*DAT_0055a7e0 + 0x20))(DAT_0055a7e0);
      }
    }
    else {
      if (DAT_0055a7e4 != (int *)0x0) {
        (**(code **)(*DAT_0055a7e4 + 0x1c))(DAT_0055a7e4);
      }
      if (DAT_0055a7dc != (int *)0x0) {
        (**(code **)(*DAT_0055a7dc + 0x1c))(DAT_0055a7dc);
      }
      if (DAT_0055a7e0 != (int *)0x0) {
        (**(code **)(*DAT_0055a7e0 + 0x1c))(DAT_0055a7e0);
        return 0;
      }
    }
  }
  return 0;
}

