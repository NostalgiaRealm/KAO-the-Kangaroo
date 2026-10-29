/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00446544 reviewed_launcher_00446544
 * Signature and identifiers may be inferred. Body: 00446544-0044656f
 * Decompiler message: 
 */

void reviewed_launcher_00446544(int *param_1,int param_2)

{
  char cVar1;
  undefined4 uVar2;
  
  cVar1 = (**(code **)(*param_1 + 0xd0))();
  if (cVar1 != '\0') {
    cVar1 = FUN_0040c1c8();
    if (cVar1 != '\0') {
      uVar2 = 1;
      goto LAB_00446567;
    }
  }
  uVar2 = 0;
LAB_00446567:
  *(undefined4 *)(param_2 + 0xc) = uVar2;
  return;
}

