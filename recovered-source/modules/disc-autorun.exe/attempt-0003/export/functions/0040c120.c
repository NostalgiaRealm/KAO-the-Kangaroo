/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040c120 FUN_0040c120
 * Signature and identifiers may be inferred. Body: 0040c120-0040c1a9
 * Decompiler message: 
 */

void FUN_0040c120(void)

{
  DWORD DVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffd0;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_18;
  DWORD local_14;
  undefined1 local_10;
  int local_c;
  undefined1 local_8;
  
  puStack_20 = &stack0xfffffffc;
  local_18 = 0;
  puStack_24 = &LAB_0040c1aa;
  puStack_28 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_28;
  DVar1 = GetLastError();
  if (DVar1 == 0) {
    piVar2 = FUN_0040b130((int *)&DAT_00407c84,'\x01',(undefined4 *)PTR_PTR_0047cb14);
  }
  else {
    local_10 = 0;
    local_14 = DVar1;
    FUN_0040a894(DVar1,&local_18);
    local_c = local_18;
    local_8 = 0xb;
    in_stack_ffffffd0 = 1;
    piVar2 = (int *)FUN_0040b16c((int)&DAT_00407c84,'\x01',(undefined4 *)PTR_PTR_0047ca38,1,
                                 &local_14);
  }
  piVar2[3] = DVar1;
  FUN_0040359c(piVar2);
  *in_FS_OFFSET = in_stack_ffffffd0;
  puStack_28 = &LAB_0040c1b1;
  FUN_00403ae8(&local_18);
  return;
}

