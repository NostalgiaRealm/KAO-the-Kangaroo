/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00409840 FUN_00409840
 * Signature and identifiers may be inferred. Body: 00409840-00409966
 * Decompiler message: 
 */

undefined1
FUN_00409840(undefined4 param_1,float param_2,undefined4 param_3,float param_4,float param_5,
            float param_6,int param_7)

{
  float fVar1;
  int iVar2;
  undefined4 local_40;
  float local_3c;
  undefined4 local_38;
  undefined4 local_34;
  float local_30;
  undefined4 local_2c;
  undefined4 local_28;
  float local_24;
  undefined4 local_20;
  undefined1 local_1c [4];
  float local_18;
  
  local_40 = param_1;
  local_3c = param_2;
  local_38 = param_3;
  if (param_7 != 0) {
    local_24 = param_2;
    local_28 = param_1;
    local_20 = param_3;
    iVar2 = thunk_FUN_00444d60(&local_28,local_1c,1,0);
    if (iVar2 == 0) {
      return 2;
    }
    if (100.0 < ABS(local_24 - param_2)) {
      return 2;
    }
    if (local_18 < 0.5) {
      return 2;
    }
  }
  fVar1 = (param_4 + param_5 + param_6) * 0.33333334;
  if (DAT_00566998 != 0) {
    local_30 = DAT_00578d28 + 64.0;
    local_34 = DAT_00578d24;
    local_2c = DAT_00578d2c;
    iVar2 = thunk_FUN_00492270(&local_40,fVar1,&local_34,0x42800000);
    if (iVar2 != 0) {
      return true;
    }
  }
  iVar2 = thunk_FUN_00425240(0,1,&local_40,fVar1,1);
  return iVar2 != 0;
}

