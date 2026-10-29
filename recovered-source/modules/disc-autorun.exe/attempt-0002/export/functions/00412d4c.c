/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00412d4c FUN_00412d4c
 * Signature and identifiers may be inferred. Body: 00412d4c-00412d72;00412d99-00412e0c
 * Decompiler message: 
 */

void FUN_00412d4c(int param_1,int *param_2,uint param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  uint local_c;
  
  local_c = param_3;
  uVar1 = FUN_00413c2c(param_1,param_2,param_3);
  switch(uVar1 & 0x7f) {
  case 0:
    FUN_00403b3c(param_2,(undefined4 *)&DAT_00412e44);
    break;
  default:
    FUN_0041201c();
    break;
  case 7:
    FUN_00412488(param_1,&local_c,1);
    FUN_00403bd0(param_2,(undefined4 *)0x0,local_c & 0xff);
    puVar2 = (undefined4 *)FUN_00403f38(param_2);
    FUN_00412488(param_1,puVar2,local_c & 0xff);
    break;
  case 8:
    FUN_00403b3c(param_2,(undefined4 *)"False");
    break;
  case 9:
    FUN_00403b3c(param_2,(undefined4 *)&DAT_00412e28);
    break;
  case 0xd:
    FUN_00403b3c(param_2,(undefined4 *)&DAT_00412e38);
  }
  return;
}

