/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020c7 thunk_FUN_0043d260
 * Signature and identifiers may be inferred. Body: 004020c7-004020cb
 * Decompiler message: 
 */

void thunk_FUN_0043d260(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined1 *puVar3;
  
  piVar2 = param_1;
  iVar1 = param_1[4];
  thunk_FUN_0042ebd0(s_chr_SwapChkPntState___i_004d0c54,iVar1);
  thunk_FUN_00418140(&DAT_0053eb78,4);
  param_1 = (int *)0x0;
  if (DAT_0053eb78 != 0) {
    puVar3 = &DAT_0052b2fb;
    do {
      thunk_FUN_00418140(puVar3 + -3,1);
      if (puVar3[-3] == '\0') {
        thunk_FUN_00418140(puVar3 + -2,1);
        thunk_FUN_00418140(puVar3,1);
        thunk_FUN_00418140(puVar3 + 1,4);
        thunk_FUN_00418140(puVar3 + 9,4);
        thunk_FUN_00418140(puVar3 + 0xd,0x48);
        thunk_FUN_00418140(puVar3 + 0x55,4);
        thunk_FUN_00418140(puVar3 + 0x59,4);
        thunk_FUN_00418140(puVar3 + 0x5d,4);
        thunk_FUN_00418140(puVar3 + 0x61,4);
        thunk_FUN_00418140(puVar3 + 0x65,4);
        thunk_FUN_00418140(puVar3 + 0x69,4);
        thunk_FUN_00418140(puVar3 + 0x79,4);
        thunk_FUN_00418140(puVar3 + 0x7d,1);
        thunk_FUN_00418140(puVar3 + 0x7e,1);
        thunk_FUN_00418140(puVar3 + 0x81,4);
        thunk_FUN_00418140(puVar3 + 0x85,4);
        thunk_FUN_00418140(puVar3 + 0x8d,4);
        thunk_FUN_00418140(puVar3 + 0x95,4);
        thunk_FUN_00418140(puVar3 + 0x99,0xc);
        thunk_FUN_00418140(puVar3 + 0xa5,0xc);
        thunk_FUN_00418140(puVar3 + 0xb1,0x68);
        thunk_FUN_00418140(puVar3 + 0x119,4);
        thunk_FUN_00418140(puVar3 + 0x11d,4);
        thunk_FUN_00418140(puVar3 + 0x121,4);
        thunk_FUN_00418140(puVar3 + 0x125,4);
        thunk_FUN_00418140(puVar3 + 0x14d,4);
        thunk_FUN_00418140(puVar3 + 0x151,4);
        thunk_FUN_00418140(puVar3 + 0x171,0xc);
        thunk_FUN_00418140(puVar3 + 0x17d,4);
        thunk_FUN_00418140(puVar3 + 0x181,4);
        thunk_FUN_00418140(puVar3 + 0x185,4);
        thunk_FUN_00418140(puVar3 + 0x189,4);
        if (*piVar2 == 1) {
          *(undefined4 *)(puVar3 + 0x95) = 0xffffffff;
          *(undefined4 *)(puVar3 + 0x91) = *(undefined4 *)(puVar3 + 0x8d);
        }
      }
      param_1 = (int *)((int)param_1 + 1);
      puVar3 = puVar3 + 400;
    } while (param_1 < DAT_0053eb78);
  }
  thunk_FUN_0042ebd0(s_chr_SwapChkPntState___i_004d0c54,piVar2[4]);
  thunk_FUN_0042ebd0(s_chr_SwapChkPntState___i_bytes_004d0c2c,piVar2[4] - iVar1);
  return;
}

