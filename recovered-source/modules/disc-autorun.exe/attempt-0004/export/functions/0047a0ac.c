/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0047a0ac FUN_0047a0ac
 * Signature and identifiers may be inferred. Body: 0047a0ac-0047a1fc;0047a228-0047a252
 * Decompiler message: 
 */

void FUN_0047a0ac(int *param_1)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_220;
  undefined1 *puStack_21c;
  undefined1 *puStack_218;
  char *pcStack_214;
  char *pcStack_210;
  undefined1 *puStack_20c;
  undefined4 local_208;
  undefined1 *puStack_204;
  undefined1 *puStack_200;
  int local_1f0;
  undefined *local_1ec;
  int local_1e8;
  undefined *local_1e4;
  undefined4 *local_1e0;
  int *local_1dc;
  undefined4 local_1d8 [115];
  char *local_c;
  undefined4 *local_8;
  
  puStack_200 = &stack0xfffffffc;
  local_1f0 = 0;
  local_1e8 = 0;
  local_1ec = (undefined *)0x0;
  local_1e4 = (undefined *)0x0;
  local_8 = (undefined4 *)0x0;
  local_1e0 = (undefined4 *)0x0;
  local_c = (char *)0x0;
  puStack_204 = &LAB_0047a253;
  local_208 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_208;
  puStack_20c = (undefined1 *)0x47a0fd;
  local_1dc = param_1;
  FUN_00479d64(&local_1e0);
  if (local_1e0 != (undefined4 *)0x0) {
    puStack_20c = (undefined1 *)0x47a11c;
    FUN_00403db4((int *)&local_1e4,local_1e0,(undefined4 *)"kao.ini");
    puStack_20c = (undefined1 *)0x47a127;
    uVar1 = FUN_004084b4(local_1e4);
    if ((char)uVar1 != '\0') {
      puStack_20c = (undefined1 *)0x47a13e;
      FUN_00403db4((int *)&local_c,local_1e0,(undefined4 *)"kao.ini");
      goto LAB_0047a180;
    }
  }
  puStack_20c = (undefined1 *)0x47a152;
  FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&local_1ec);
  puStack_20c = (undefined1 *)0x47a163;
  FUN_00408584(local_1ec,&local_1e8);
  puStack_20c = (undefined1 *)local_1e8;
  pcStack_210 = "data\\";
  pcStack_214 = "kao.ini";
  puStack_218 = (undefined1 *)0x47a180;
  FUN_00403e28((int *)&local_c,3);
LAB_0047a180:
  puStack_21c = &LAB_0047a1fd;
  uStack_220 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_220;
  puStack_218 = &stack0xfffffffc;
  FUN_0040578e(local_1d8,local_c);
  FUN_00405a0f((undefined *)local_1d8);
  FUN_00479f58((byte *)"Language",&local_1f0,extraout_ECX,(int)&stack0xfffffffc);
  FUN_00403b80((int *)&local_8,local_1f0);
  FUN_00405830((undefined *)local_1d8);
  if (local_8 == (undefined4 *)0x0) {
    FUN_00403b80((int *)&local_8,0x47a2a0);
  }
  FUN_00403b3c(local_1dc,local_8);
  *in_FS_OFFSET = uStack_220;
  *in_FS_OFFSET = pcStack_214;
  puStack_20c = &LAB_0047a25a;
  pcStack_210 = (char *)0x47a245;
  FUN_00403b0c(&local_1f0,5);
  pcStack_210 = (char *)0x47a252;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

