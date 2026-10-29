/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040a990 FUN_0040a990
 * Signature and identifiers may be inferred. Body: 0040a990-0040aaa2
 * Decompiler message: 
 */

void FUN_0040a990(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 *local_1c;
  undefined4 *local_18;
  undefined4 *local_14;
  undefined4 *local_10;
  int local_c;
  LCID local_8;
  
  puStack_2c = &stack0xfffffffc;
  local_8 = 0;
  local_c = 0;
  local_10 = (undefined4 *)0x0;
  local_14 = (undefined4 *)0x0;
  local_18 = (undefined4 *)0x0;
  local_1c = (undefined4 *)0x0;
  puStack_30 = &LAB_0040aaa3;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = GetThreadLocale();
  iVar1 = 1;
  piVar2 = (int *)&DAT_0047d518;
  piVar3 = (int *)&DAT_0047d548;
  do {
    FUN_0040a954(iVar1 + 0x43,iVar1 + -1,0x47b16c,(int *)&local_10,0xb,(int)&stack0xfffffffc);
    FUN_00403b3c(piVar2,local_10);
    FUN_0040a954(iVar1 + 0x37,iVar1 + -1,0x47b19c,(int *)&local_14,0xb,(int)&stack0xfffffffc);
    FUN_00403b3c(piVar3,local_14);
    iVar1 = iVar1 + 1;
    piVar3 = piVar3 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar1 != 0xd);
  iVar1 = 1;
  piVar2 = (int *)&DAT_0047d578;
  piVar3 = (int *)&DAT_0047d594;
  do {
    local_c = (iVar1 + 5) % 7;
    FUN_0040a954(local_c + 0x31,iVar1 + -1,0x47b1cc,(int *)&local_18,6,(int)&stack0xfffffffc);
    FUN_00403b3c(piVar2,local_18);
    FUN_0040a954(local_c + 0x2a,iVar1 + -1,0x47b1e8,(int *)&local_1c,6,(int)&stack0xfffffffc);
    FUN_00403b3c(piVar3,local_1c);
    iVar1 = iVar1 + 1;
    piVar3 = piVar3 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar1 != 8);
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0040aaaa;
  puStack_30 = (undefined1 *)0x40aaa2;
  FUN_00403b0c((int *)&local_1c,4);
  return;
}

