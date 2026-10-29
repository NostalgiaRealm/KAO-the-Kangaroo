/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00413754 FUN_00413754
 * Signature and identifiers may be inferred. Body: 00413754-004137b2
 * Decompiler message: 
 */

void FUN_00413754(undefined4 *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *local_14;
  undefined1 local_10;
  int local_c;
  undefined1 local_8;
  
  iVar2 = 0;
  FUN_00403ae8(param_2);
  if (DAT_0047d618 != (code *)0x0) {
    FUN_00403b3c(param_2,param_1);
    while( true ) {
      iVar1 = (*DAT_0047d618)(*param_2);
      if (iVar1 == 0) break;
      iVar2 = iVar2 + 1;
      local_10 = 0xb;
      local_8 = 0;
      local_14 = param_1;
      local_c = iVar2;
      FUN_00408e40((byte *)"%s_%d",&local_14,1,param_2);
    }
  }
  return;
}

