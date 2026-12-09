/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00413284 FUN_00413284
 * Signature and identifiers may be inferred. Body: 00413284-004132c0
 * Decompiler message: 
 */

void FUN_00413284(int param_1,int param_2,undefined4 *param_3,int param_4)

{
  int *piVar1;
  
  piVar1 = FUN_00411b30((int *)&DAT_00411b08,'\x01',param_1,param_3,(undefined4 *)0x0,param_2,
                        *(int *)(*(int *)(param_4 + -4) + 0x18));
  FUN_0040f704(*(int **)(*(int *)(param_4 + -4) + 0x30),(int)piVar1);
  return;
}

