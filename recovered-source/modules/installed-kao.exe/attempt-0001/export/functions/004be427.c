/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be427 FUN_004be427
 * Signature and identifiers may be inferred. Body: 004be427-004be4a0
 * Decompiler message: 
 */

undefined4 FUN_004be427(uint param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (param_1 < DAT_006495dc) {
    iVar2 = (param_1 & 0x1f) * 8;
    piVar1 = (int *)((&DAT_006494a0)[(int)param_1 >> 5] + iVar2);
    if (((*(byte *)(piVar1 + 1) & 1) != 0) && (*piVar1 != -1)) {
      if (DAT_004e073c == 1) {
        if (param_1 == 0) {
          uVar3 = 0xfffffff6;
        }
        else if (param_1 == 1) {
          uVar3 = 0xfffffff5;
        }
        else {
          if (param_1 != 2) goto LAB_004be480;
          uVar3 = 0xfffffff4;
        }
        CallDLL(uVar3,0);
      }
LAB_004be480:
      *(undefined4 *)((&DAT_006494a0)[(int)param_1 >> 5] + iVar2) = 0xffffffff;
      return 0;
    }
  }
  DAT_00647bc0 = 0;
  DAT_00647bbc = 9;
  return 0xffffffff;
}

