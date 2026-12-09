/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041ace8 FUN_0041ace8
 * Signature and identifiers may be inferred. Body: 0041ace8-0041ad46
 * Decompiler message: 
 */

undefined4 FUN_0041ace8(undefined4 param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int local_70 [10];
  int local_48;
  
  iVar1 = FUN_0041139c(param_2);
  iVar2 = FUN_00411380(param_2);
  if (100 < iVar1 - iVar2) {
    (**(code **)(*param_2 + 4))(param_2,local_70,100);
    uVar3 = (**(code **)(*param_2 + 0xc))(param_2,0xffffff9c,CONCAT22(extraout_var,1));
    if ((local_70[0] == 1) && (local_48 == 0x464d4520)) {
      return CONCAT31((int3)((uint)uVar3 >> 8),1);
    }
  }
  return 0;
}

