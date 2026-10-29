/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043a49c FUN_0043a49c
 * Signature and identifiers may be inferred. Body: 0043a49c-0043a576
 * Decompiler message: 
 */

void FUN_0043a49c(undefined *param_1)

{
  undefined4 uVar1;
  int iVar2;
  ushort uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined *local_c;
  undefined *local_8;
  
  local_c = (undefined *)0x0;
  puStack_1c = (undefined1 *)0x43a4b5;
  local_8 = param_1;
  FUN_00403f1c((int)param_1);
  puStack_20 = &LAB_0043a577;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = &stack0xfffffffc;
  do {
    do {
      uVar1 = FUN_0043a440((int *)&local_8,DAT_0047b880);
    } while ((char)uVar1 != '\0');
    uVar1 = FUN_0043a440((int *)&local_8,&DAT_0043a590);
  } while ((((char)uVar1 != '\0') ||
           (uVar1 = FUN_0043a440((int *)&local_8,DAT_0047b884), (char)uVar1 != '\0')) ||
          (uVar1 = FUN_0043a440((int *)&local_8,DAT_0047b888), (char)uVar1 != '\0'));
  if (local_8 != (undefined *)0x0) {
    uVar3 = 8;
    do {
      FUN_0043a23c(uVar3,(int *)&local_c);
      iVar2 = FUN_00407fe4(local_8,local_c);
      if (iVar2 == 0) break;
      uVar3 = uVar3 + 1;
    } while (uVar3 != 0x256);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0043a57e;
  puStack_20 = (undefined1 *)0x43a576;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

