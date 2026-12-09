/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000e740 gap_routine_1000e740
 * Signature and identifiers may be inferred. Body: 1000e740-1000e800
 * Decompiler message: 
 */

void gap_routine_1000e740(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  
  if (DAT_1001bf08 == 0) {
    DAT_1001bf08 = 0x200;
  }
  else if (DAT_1001bf08 < 0x14) {
    DAT_1001bf08 = 0x14;
  }
  DAT_1001bf0c = FUN_1000f740(DAT_1001bf08,4);
  if (DAT_1001bf0c == (LPVOID)0x0) {
    DAT_1001bf08 = 0x14;
    DAT_1001bf0c = FUN_1000f740(0x14,4);
    if (DAT_1001bf0c == (LPVOID)0x0) {
      __amsg_exit(0x1a);
    }
  }
  iVar3 = 0x10017338;
  iVar1 = 0;
  do {
    iVar2 = iVar1 + 4;
    *(int *)((int)DAT_1001bf0c + iVar1) = iVar3;
    iVar3 = iVar3 + 0x20;
    iVar1 = iVar2;
  } while (iVar2 < 0x50);
  uVar5 = 0;
  puVar4 = (undefined4 *)0x10017348;
  do {
    iVar1 = *(int *)(*(int *)((int)&DAT_1001cf20 + ((int)(uVar5 & 0xffffffe7) >> 3)) +
                    (uVar5 & 0x1f) * 8);
    if ((iVar1 == -1) || (iVar1 == 0)) {
      *puVar4 = 0xffffffff;
    }
    puVar4 = puVar4 + 8;
    uVar5 = uVar5 + 1;
  } while (puVar4 < (undefined4 *)0x100173a8);
  return;
}

