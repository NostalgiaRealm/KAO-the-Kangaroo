/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004115a4 FUN_004115a4
 * Signature and identifiers may be inferred. Body: 004115a4-00411658
 * Decompiler message: 
 */

int * FUN_004115a4(int *param_1,char param_2,undefined *param_3,ushort param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined *extraout_ECX;
  char extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffd4;
  undefined4 in_stack_ffffffd8;
  undefined *local_10;
  undefined1 local_c;
  char local_5;
  
  local_5 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffd4,in_stack_ffffffd8);
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  if (param_4 == 0xffff) {
    iVar1 = FUN_004083bc(param_3);
    param_1[1] = iVar1;
    if (iVar1 < 0) {
      local_c = 0xb;
      local_10 = param_3;
      uVar2 = FUN_0040b16c((int)&DAT_0040dd4c,'\x01',(undefined4 *)PTR_PTR_0047cd08,0,&local_10);
      FUN_0040359c(uVar2);
    }
  }
  else {
    iVar1 = FUN_0040837c(param_3,(uint)param_4);
    param_1[1] = iVar1;
    if (param_1[1] < 0) {
      local_c = 0xb;
      local_10 = param_3;
      uVar2 = FUN_0040b16c((int)&DAT_0040dda8,'\x01',(undefined4 *)PTR_PTR_0047cd20,0,&local_10);
      FUN_0040359c(uVar2);
    }
  }
  if (local_5 != '\0') {
    FUN_0040319c(param_1);
    *in_FS_OFFSET = in_stack_ffffffd4;
  }
  return param_1;
}

