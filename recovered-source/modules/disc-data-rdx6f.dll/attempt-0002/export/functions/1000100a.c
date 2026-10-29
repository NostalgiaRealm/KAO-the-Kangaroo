/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000100a thunk_FUN_10006130
 * Signature and identifiers may be inferred. Body: 1000100a-1000100e
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10006130(int param_1)

{
  int *piVar1;
  code *pcVar2;
  
  if ((&DAT_10031d44)[param_1 * 0x8d] == 0) {
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
  if (*(undefined **)(&DAT_10031d38 + param_1 * 0x234) != (undefined *)0x0) {
    FUN_10007370(*(undefined **)(&DAT_10031d38 + param_1 * 0x234));
  }
  if (*(undefined **)(&DAT_10031d3c + param_1 * 0x234) != (undefined *)0x0) {
    FUN_10007370(*(undefined **)(&DAT_10031d3c + param_1 * 0x234));
  }
  piVar1 = (int *)(&DAT_10031d30)[param_1 * 0x8d];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    (&DAT_10031d30)[param_1 * 0x8d] = 0;
  }
  piVar1 = (int *)(&DAT_10031d34)[param_1 * 0x8d];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
    (&DAT_10031d34)[param_1 * 0x8d] = 0;
  }
  if ((undefined *)(&DAT_10031f58)[param_1 * 0x8d] != (undefined *)0x0) {
    FUN_10007370((undefined *)(&DAT_10031f58)[param_1 * 0x8d]);
    (&DAT_10031f58)[param_1 * 0x8d] = 0;
  }
  if ((undefined *)(&DAT_10031f5c)[param_1 * 0x8d] != (undefined *)0x0) {
    FUN_10007370((undefined *)(&DAT_10031f5c)[param_1 * 0x8d]);
    (&DAT_10031f5c)[param_1 * 0x8d] = 0;
  }
  (&DAT_10031d44)[param_1 * 0x8d] = 0;
  return;
}

