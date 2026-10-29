/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f86 thunk_FUN_00494cc0
 * Signature and identifiers may be inferred. Body: 00402f86-00402f8a
 * Decompiler message: 
 */

void thunk_FUN_00494cc0(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  if (0 < DAT_005b4580) {
    piVar2 = &DAT_005b4554;
    do {
      iVar1 = *piVar2;
      if (*(int *)(iVar1 + 0x8154) == 0) {
        (*DAT_005ccdb0)(*(undefined4 *)(iVar1 + 0x2048),iVar1 + 0x2950,
                        *(undefined4 *)(iVar1 + 0x2d50));
        *(undefined4 *)(iVar1 + 0x8158) = 0;
        *(undefined4 *)(iVar1 + 0x8154) = 1;
      }
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar3 < DAT_005b4580);
  }
  return;
}

