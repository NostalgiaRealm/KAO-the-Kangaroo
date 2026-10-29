/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402dd3 thunk_FUN_00494c00
 * Signature and identifiers may be inferred. Body: 00402dd3-00402dd7
 * Decompiler message: 
 */

void thunk_FUN_00494c00(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  DAT_005b457c = DAT_005b457c + 1;
  DAT_005b4584._0_2_ = (short)DAT_005b4584 + 1;
  if (((DAT_005b457c & 7) == 0) && (iVar3 = 0, 0 < DAT_005b4580)) {
    piVar2 = &DAT_005b4554;
    do {
      iVar1 = *piVar2;
      if (*(int *)(iVar1 + 0x8158) != 0) {
        if (*(int *)(iVar1 + 0x204c) == 1) {
          thunk_FUN_004946d0();
        }
        else {
          thunk_FUN_00494980(iVar1);
        }
        *(undefined4 *)(iVar1 + 0x8154) = 0;
      }
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar3 < DAT_005b4580);
  }
  return;
}

