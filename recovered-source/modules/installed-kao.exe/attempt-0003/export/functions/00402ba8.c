/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ba8 thunk_FUN_00499350
 * Signature and identifiers may be inferred. Body: 00402ba8-00402bac
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00499350(undefined4 param_1)

{
  int iVar1;
  code *pcVar2;
  int *piVar3;
  int *piVar4;
  undefined4 unaff_retaddr;
  
  DAT_005ccdd4 = 0;
  DAT_005ccdd8 = CallDLL(param_1);
  if (DAT_005ccdd8 == 0) {
    iVar1 = FUN_004b4199(param_1,&DAT_004d30f8);
    if (iVar1 == 0) {
      thunk_FUN_0042ec60(s_File_not_found___s___004deab0,param_1);
    }
    FUN_004b40cc(iVar1);
    thunk_FUN_00451800(&stack0xfffffbfc,s__MiscError1__004dea98,&DAT_004deaa8);
    thunk_FUN_0042ec60(&stack0xfffffbfc);
  }
  pcVar2 = (code *)CallDLL(DAT_005ccdd8,param_1);
  if (pcVar2 == (code *)0x0) {
    thunk_FUN_0042ec60(s_rapi__Export___s__not_found__004dea74,param_1);
  }
  _DAT_004de9bc = unaff_retaddr;
  piVar3 = (int *)(*pcVar2)(&DAT_004de9b8);
  if (piVar3 == (int *)0x0) {
    thunk_FUN_0042ec60(s_rapi__Unable_to_query_rasterizat_004dea3c);
  }
  if (*piVar3 != 0xac) {
    thunk_FUN_0042ec60(s_rapi__Invalid_export_data_size__004dea14);
  }
  if (piVar3[1] != 0x14) {
    thunk_FUN_0042ec60(s_rapi__Invalid_library_version__u_004de9ec,piVar3[1]);
  }
  if (piVar3[2] != 0) {
    thunk_FUN_0042ebd0(s_RInterface____s__004de9d4,piVar3[2]);
  }
  piVar4 = &DAT_005ccd28;
  for (iVar1 = 0x2b; iVar1 != 0; iVar1 = iVar1 + -1) {
    *piVar4 = *piVar3;
    piVar3 = piVar3 + 1;
    piVar4 = piVar4 + 1;
  }
  DAT_005ccdd4 = 1;
  return;
}

