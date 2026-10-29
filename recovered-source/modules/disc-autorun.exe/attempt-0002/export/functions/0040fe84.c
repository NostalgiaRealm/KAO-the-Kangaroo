/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040fe84 FUN_0040fe84
 * Signature and identifiers may be inferred. Body: 0040fe84-0040ff39
 * Decompiler message: 
 */

void FUN_0040fe84(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  int local_118;
  undefined1 local_114;
  byte *local_110;
  undefined1 local_10c;
  byte local_108 [256];
  int local_8;
  
  puStack_124 = &stack0xfffffffc;
  local_8 = 0;
  puStack_128 = &LAB_0040ff3a;
  puStack_12c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_12c;
  if (param_2 == (int *)0x0) {
    FUN_00403b80(&local_8,0x40ff50);
  }
  else {
    puStack_124 = &stack0xfffffffc;
    FUN_00402d90(*param_2,local_108);
    FUN_00403d0c(&local_8,local_108);
  }
  local_118 = local_8;
  local_114 = 0xb;
  FUN_00402d90(*param_1,local_108);
  local_110 = local_108;
  local_10c = 4;
  uVar2 = 1;
  uVar1 = FUN_0040b16c((int)&DAT_00407948,'\x01',(undefined4 *)PTR_PTR_0047cbc8,1,&local_118);
  FUN_0040359c(uVar1);
  *in_FS_OFFSET = uVar2;
  puStack_12c = &LAB_0040ff41;
  FUN_00403ae8(&local_8);
  return;
}

