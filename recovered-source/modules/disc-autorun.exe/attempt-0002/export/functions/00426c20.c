/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426c20 FUN_00426c20
 * Signature and identifiers may be inferred. Body: 00426c20-00426c53
 * Decompiler message: 
 */

void FUN_00426c20(int *param_1,undefined1 param_2)

{
  bool bVar1;
  int *piVar2;
  
  *(undefined1 *)(param_1 + 0x7e) = param_2;
  bVar1 = FUN_00432690((int)param_1);
  if (bVar1) {
    piVar2 = FUN_00441ec4(param_1);
    if (piVar2 != (int *)0x0) {
      FUN_0042d260((int)piVar2,0xb007,0,piVar2[0x82]);
    }
  }
  return;
}

