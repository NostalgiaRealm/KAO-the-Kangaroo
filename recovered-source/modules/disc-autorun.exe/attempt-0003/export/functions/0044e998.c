/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044e998 reviewed_launcher_0044e998
 * Signature and identifiers may be inferred. Body: 0044e998-0044ea3b
 * Decompiler message: 
 */

void reviewed_launcher_0044e998
               (undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int extraout_ECX;
  int extraout_ECX_00;
  int iVar2;
  int *in_FS_OFFSET;
  byte **ppbVar3;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 *puStack_10;
  byte *pbStack_c;
  undefined4 uStack_8;
  
  puStack_1c = &stack0xfffffffc;
  pbStack_c = (byte *)0x0;
  puStack_10 = (undefined4 *)0x0;
  puStack_20 = &LAB_0044ea3c;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  ppbVar3 = &pbStack_c;
  uStack_8 = param_3;
  (**(code **)*param_1)(param_1,param_2,param_3,ppbVar3,0);
  iVar1 = FUN_00403d68((int)pbStack_c);
  iVar2 = extraout_ECX;
  if (((2 < iVar1) && (*pbStack_c == 0x30)) && ((pbStack_c[1] == 0x58 || (pbStack_c[1] == 0x78)))) {
    FUN_00403f70((int)pbStack_c,3,0x7fffffff,(int *)&puStack_10);
    FUN_00403db4((int *)&pbStack_c,(undefined4 *)&DAT_0044ea58,puStack_10);
    iVar2 = extraout_ECX_00;
  }
  FUN_00408364(pbStack_c,param_4,iVar2);
  *in_FS_OFFSET = (int)ppbVar3;
  puStack_24 = &LAB_0044ea43;
  FUN_00403b0c((int *)&puStack_10,2);
  return;
}

