/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044e550 FUN_0044e550
 * Signature and identifiers may be inferred. Body: 0044e550-0044e5ef
 * Decompiler message: 
 */

void FUN_0044e550(uint *param_1,byte param_2,ushort param_3,undefined4 *param_4,int param_5,
                 int param_6,int param_7)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x44e571;
  piVar1 = (int *)FUN_0044df9c(param_1,param_2,param_3);
  puStack_20 = &LAB_0044e5f0;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  piVar1[0x54] = param_7;
  puStack_1c = &stack0xfffffffc;
  FUN_00403b3c(piVar1 + 0x89,param_4);
  if (-1 < param_6) {
    FUN_0042badc(piVar1,param_6);
  }
  if (-1 < param_5) {
    FUN_0042bafc(piVar1,param_5);
  }
  if ((param_5 < 0) && (param_6 < 0)) {
    FUN_00444f1c((int)piVar1,'\x04');
  }
  (**(code **)(*piVar1 + 0xd8))();
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0044e5f7;
  puStack_20 = (undefined1 *)0x44e5ef;
  FUN_00402e44(piVar1);
  return;
}

