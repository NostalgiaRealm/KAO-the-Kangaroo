/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00461528 FUN_00461528
 * Signature and identifiers may be inferred. Body: 00461528-00461563
 * Decompiler message: 
 */

void FUN_00461528(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x19e);
  if (*(int *)(iVar1 + 0x10) != 0) {
    if (*(int *)(param_1 + 0x4c) != 0) {
      iVar2 = FUN_00461b78(param_1);
      if (iVar2 != 0) {
        *(undefined1 **)(iVar1 + 0xc) = &LAB_00461c88;
        goto LAB_00461559;
      }
    }
    *(code **)(iVar1 + 0xc) = FUN_004619a8;
  }
LAB_00461559:
  *(undefined4 *)(param_1 + 0x98) = 0;
  return;
}

