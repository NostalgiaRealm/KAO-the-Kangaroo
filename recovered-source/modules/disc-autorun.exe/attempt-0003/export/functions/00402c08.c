/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00402c08 FUN_00402c08
 * Signature and identifiers may be inferred. Body: 00402c08-00402c2d
 * Decompiler message: 
 */

void FUN_00402c08(undefined *param_1,uint param_2,int param_3)

{
  int iVar1;
  byte local_20 [32];
  
  iVar1 = 0;
  if (param_3 < 0x20) {
    iVar1 = param_3;
  }
  FUN_00402adc(param_2,iVar1,(char *)local_20);
  FUN_00405ad2(param_1,local_20,param_3);
  return;
}

