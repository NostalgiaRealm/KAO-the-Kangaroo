/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b9425 FUN_004b9425
 * Signature and identifiers may be inferred. Body: 004b9425-004b94d7
 * Decompiler message: 
 */

undefined4 FUN_004b9425(uint param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  if (DAT_006495dc <= param_1) {
    DAT_00647bc0 = 0;
    DAT_00647bbc = 9;
    return 0xffffffff;
  }
  iVar4 = (param_1 & 0x1f) * 8;
  if ((*(byte *)((&DAT_006494a0)[(int)param_1 >> 5] + 4 + iVar4) & 1) == 0) {
    DAT_00647bbc = 9;
    DAT_00647bc0 = 0;
    return 0xffffffff;
  }
  iVar1 = FUN_004be4a1(param_1);
  if (iVar1 != -1) {
    if ((param_1 == 1) || (param_1 == 2)) {
      iVar1 = FUN_004be4a1(2);
      iVar2 = FUN_004be4a1(1);
      if (iVar2 == iVar1) goto LAB_004b949e;
    }
    uVar3 = FUN_004be4a1(param_1);
    iVar1 = CallDLL(uVar3);
    if (iVar1 == 0) {
      iVar1 = CallDLL();
      goto LAB_004b94a0;
    }
  }
LAB_004b949e:
  iVar1 = 0;
LAB_004b94a0:
  FUN_004be427(param_1);
  *(undefined1 *)((&DAT_006494a0)[(int)param_1 >> 5] + 4 + iVar4) = 0;
  if (iVar1 == 0) {
    return 0;
  }
  FUN_004bcb92(iVar1);
  return 0xffffffff;
}

