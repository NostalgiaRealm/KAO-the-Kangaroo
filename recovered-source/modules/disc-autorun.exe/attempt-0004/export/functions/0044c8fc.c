/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044c8fc reviewed_launcher_0044c8fc
 * Signature and identifiers may be inferred. Body: 0044c8fc-0044c9ac
 * Decompiler message: 
 */

void reviewed_launcher_0044c8fc(int *param_1)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_2c;
  int aiStack_1c [4];
  undefined1 uStack_9;
  int *piStack_8;
  
  piStack_8 = param_1;
  if ((*(byte *)(param_1 + 8) & 0x10) != 0) {
    piVar1 = (int *)param_1[0x48];
    FUN_00417470((int *)piVar1[4],1);
    FUN_00417794((int *)piVar1[5],'\x01');
    uStackY_2c = 0x44c945;
    FUN_00417b58(piVar1,0,0,piStack_8[0xf],piStack_8[0xe]);
  }
  uStack_9 = (undefined1)piStack_8[0x4f];
  *(undefined1 *)(piStack_8 + 0x4f) = 1;
  uStackY_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_2c;
  piVar1 = (int *)piStack_8[0x48];
  FUN_0044c85c(piStack_8,aiStack_1c);
  FUN_00417ba8(piVar1,aiStack_1c,*(int **)(piStack_8[0x4a] + 4));
  *in_FS_OFFSET = uStackY_2c;
  *(undefined1 *)(piStack_8 + 0x4f) = uStack_9;
  return;
}

