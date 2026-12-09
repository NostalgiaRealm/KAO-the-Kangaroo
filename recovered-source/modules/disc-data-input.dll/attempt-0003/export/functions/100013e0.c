/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100013e0 FUN_100013e0
 * Signature and identifiers may be inferred. Body: 100013e0-1000149c
 * Decompiler message: 
 */

undefined4 FUN_100013e0(void)

{
  int iVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int *apiStack_54 [9];
  byte abStack_30 [36];
  int iStack_c;
  
  if (DAT_1000a564 == (int *)0x0) {
    return 1;
  }
  apiStack_54[0] = DAT_1000a564;
  iVar1 = (**(code **)(*DAT_1000a564 + 100))();
  if (iVar1 != 0) {
    return 0;
  }
  iVar4 = 0x50;
  piVar3 = DAT_1000a564;
  iVar1 = (**(code **)(*DAT_1000a564 + 0x24))(DAT_1000a564,0x50,apiStack_54);
  if (iVar1 != 0) {
    if (iVar1 == -0x7ff8ffe2) {
      FUN_100010f0();
    }
    return 0;
  }
  DAT_1000a544 = piVar3;
  DAT_1000a548 = iVar4;
  if ((int)piVar3 < 0) {
    *(undefined1 *)(iStack_c + 0xfe) = 0x80;
  }
  if (0 < (int)DAT_1000a544) {
    *(undefined1 *)(iStack_c + 0xff) = 0x80;
  }
  bVar2 = false;
  if (DAT_1000a548 < 0) {
    *(undefined1 *)(iStack_c + 0xfc) = 0x80;
    bVar2 = DAT_1000a548 < 0;
  }
  if (DAT_1000a548 != 0 && !bVar2) {
    *(undefined1 *)(iStack_c + 0xfd) = 0x80;
  }
  iVar1 = 0;
  do {
    if ((abStack_30[iVar1] & 0x80) != 0) {
      *(undefined1 *)(iVar1 + 0x104 + iStack_c) = 1;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x10);
  return 1;
}

