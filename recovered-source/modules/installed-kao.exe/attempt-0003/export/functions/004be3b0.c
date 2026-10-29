/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be3b0 FUN_004be3b0
 * Signature and identifiers may be inferred. Body: 004be3b0-004be426
 * Decompiler message: 
 */

undefined4 FUN_004be3b0(uint param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 < DAT_006495dc) {
    iVar1 = (param_1 & 0x1f) * 8;
    if (*(int *)((&DAT_006494a0)[(int)param_1 >> 5] + iVar1) == -1) {
      if (DAT_004e073c == 1) {
        if (param_1 == 0) {
          uVar2 = 0xfffffff6;
        }
        else if (param_1 == 1) {
          uVar2 = 0xfffffff5;
        }
        else {
          if (param_1 != 2) goto LAB_004be406;
          uVar2 = 0xfffffff4;
        }
        CallDLL(uVar2,param_2);
      }
LAB_004be406:
      *(undefined4 *)((&DAT_006494a0)[(int)param_1 >> 5] + iVar1) = param_2;
      return 0;
    }
  }
  DAT_00647bc0 = 0;
  DAT_00647bbc = 9;
  return 0xffffffff;
}

