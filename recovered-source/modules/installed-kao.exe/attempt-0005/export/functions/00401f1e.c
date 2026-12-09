/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f1e thunk_FUN_0042a100
 * Signature and identifiers may be inferred. Body: 00401f1e-00401f22
 * Decompiler message: 
 */

void thunk_FUN_0042a100(uint *param_1,undefined4 param_2)

{
  uint *puVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iStack_8;
  int iStack_4;
  
  uVar2 = thunk_FUN_0049ac00(param_2,1,0x10,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  thunk_FUN_0049a830(&iStack_8,4,uVar2,0x11,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  if (iStack_8 != 0x4b433854) {
    thunk_FUN_0042ec60(s__s__invalid_file_signature__004cfd50,param_2);
  }
  thunk_FUN_0049a830(&iStack_4,4,uVar2,0x14,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  if (iStack_4 != 2) {
    thunk_FUN_0042ec60(s__s__invalid_version__004cfd34,param_2);
  }
  thunk_FUN_0049a830(param_1,4,uVar2,0x17,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  puVar1 = param_1 + 1;
  thunk_FUN_0049a830(puVar1,4,uVar2,0x18,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  if ((*param_1 == 0) || (*puVar1 == 0)) {
    thunk_FUN_0042ec60(s_cma_Load_____s__no_cameras_004cfd14,param_2);
  }
  uVar3 = thunk_FUN_0049a380(*param_1 << 2,0x1b,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  param_1[2] = uVar3;
  uVar3 = thunk_FUN_0049a380(*param_1 << 5,0x1c,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  param_1[3] = uVar3;
  uVar3 = 0;
  if (*param_1 != 0) {
    do {
      uVar4 = thunk_FUN_0049a8d0(0x20,uVar2,0x1f,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
      *(undefined4 *)(param_1[3] + uVar3 * 4) = uVar4;
      uVar4 = thunk_FUN_0049a8d0(*puVar1 * 0x14,uVar2,0x21,
                                 s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
      *(undefined4 *)(param_1[2] + uVar3 * 4) = uVar4;
      uVar3 = uVar3 + 1;
    } while (uVar3 < *param_1);
  }
  thunk_FUN_0049a830(&iStack_8,4,uVar2,0x25,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  if (iStack_8 != 0x696e6966) {
    thunk_FUN_0042ec60(s__s__invalid_fini_signature__004cfcf0,param_2);
  }
  thunk_FUN_0049aa80(uVar2,0x28,s_C__Tate_Tatuator_denis_asrc_cmaf_004cfd74);
  return;
}

