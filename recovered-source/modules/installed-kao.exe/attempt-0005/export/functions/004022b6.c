/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004022b6 thunk_FUN_0042a2e0
 * Signature and identifiers may be inferred. Body: 004022b6-004022ba
 * Decompiler message: 
 */

void thunk_FUN_0042a2e0(uint *param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if (*param_1 != 0) {
    do {
      thunk_FUN_0049a740(*(undefined4 *)(param_1[2] + uVar1 * 4),0x2f,
                         s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
      thunk_FUN_0049a740(*(undefined4 *)(param_1[3] + uVar1 * 4),0x30,
                         s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
      uVar1 = uVar1 + 1;
    } while (uVar1 < *param_1);
  }
  thunk_FUN_0049a740(param_1[2],0x32,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  thunk_FUN_0049a740(param_1[3],0x33,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}

