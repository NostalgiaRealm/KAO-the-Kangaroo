/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00413b48 FUN_00413b48
 * Signature and identifiers may be inferred. Body: 00413b48-00413b83
 * Decompiler message: 
 */

void FUN_00413b48(int param_1,int *param_2,uint param_3)

{
  undefined4 *puVar1;
  uint local_c;
  
  local_c = param_3;
  FUN_00412488(param_1,&local_c,1);
  FUN_00403bd0(param_2,(undefined4 *)0x0,local_c & 0xff);
  puVar1 = (undefined4 *)FUN_00403f38(param_2);
  FUN_00412488(param_1,puVar1,local_c & 0xff);
  return;
}

