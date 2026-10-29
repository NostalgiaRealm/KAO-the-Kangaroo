/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00430b4c reviewed_launcher_00430b4c
 * Signature and identifiers may be inferred. Body: 00430b4c-00430b9b
 * Decompiler message: 
 */

void reviewed_launcher_00430b4c(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = func_0x0040edd8(param_3,param_4 & 0xffff);
  iVar2 = FUN_0042d260(param_1,0xb038,param_2,uVar1);
  if ((-1 < iVar2) && (*(short *)(param_1 + 0x18a) != 0)) {
    (**(code **)(param_1 + 0x188))(*(undefined4 *)(param_1 + 0x18c),param_1,param_2,param_4,param_3)
    ;
  }
  return;
}

