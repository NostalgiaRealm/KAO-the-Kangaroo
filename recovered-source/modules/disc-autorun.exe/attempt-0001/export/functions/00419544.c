/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419544 FUN_00419544
 * Signature and identifiers may be inferred. Body: 00419544-0041957f
 * Decompiler message: 
 */

void FUN_00419544(int *param_1,int *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int *piVar4;
  
  uVar3 = *(undefined4 *)(*param_1 + 0x30);
  uVar2 = *(undefined4 *)(*param_1 + 0x44);
  piVar4 = param_1;
  uVar1 = FUN_004194ec();
  (**(code **)(*param_2 + 8))(param_2,&DAT_00419588,uVar1,uVar2,param_1,uVar3,piVar4);
  return;
}

