/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00459d64 FUN_00459d64
 * Signature and identifiers may be inferred. Body: 00459d64-00459da8
 * Decompiler message: 
 */

undefined1 FUN_00459d64(int *param_1,int *param_2)

{
  undefined1 uVar1;
  undefined4 uVar2;
  
  uVar1 = 0;
  uVar2 = FUN_00402fbc(param_2,(int)&LAB_0045923c);
  if ((char)uVar2 != '\0') {
    if ((*(int *)(param_1[8] + 8) == 0) || (*(int *)(param_2[8] + 8) == 0)) {
      uVar1 = param_1[8] == param_2[8];
    }
    else {
      uVar1 = FUN_00419590(param_1,param_2);
    }
  }
  return uVar1;
}

