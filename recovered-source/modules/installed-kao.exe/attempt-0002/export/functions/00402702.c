/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402702 reviewed_ilt_target_0040f890
 * Signature and identifiers may be inferred. Body: 00402702-00402706
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_0040f890(void)

{
  undefined4 *puVar1;
  
  if (_DAT_0052194c != 0) {
    puVar1 = (undefined4 *)
             (_DAT_00521948 +
             (int)(((ulonglong)(uint)(DAT_00557d3c * 0x14) / 0x7d) % (ulonglong)_DAT_0052194c) * 8);
    thunk_FUN_004471e0(*puVar1,puVar1[1],_DAT_00521944,_DAT_00521940,
                       (uint)(DAT_00632c88 - _DAT_00521944) >> 1,
                       (uint)(DAT_00628c74 - _DAT_00521940) >> 1,_DAT_00521944,1);
  }
  return;
}

