/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10006470 FUN_10006470
 * Signature and identifiers may be inferred. Body: 10006470-10006533
 * Decompiler message: 
 */

int __cdecl
FUN_10006470(int param_1,int param_2,undefined4 *param_3,undefined4 *param_4,undefined4 param_5,
            int param_6)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = thunk_FUN_10006040(param_1,param_2,param_3,0);
  (&DAT_10031d50)[iVar1 * 0x8d] = param_6;
  (&DAT_10031d48)[iVar1 * 0x8d] = param_1;
  (&DAT_10031d4c)[iVar1 * 0x8d] = param_2;
  *(undefined4 *)(&DAT_10031d40 + iVar1 * 0x234) = param_5;
  (&DAT_10031f60)[iVar1 * 0x8d] = 0;
  if (param_6 == 0) {
    puVar2 = thunk_FUN_100063d0(param_3,((-(uint)(param_4 != (undefined4 *)0x0) & 0xfffffffd) + 4) *
                                        param_1 * param_2);
    (&DAT_10031f58)[iVar1 * 0x8d] = puVar2;
    puVar2 = thunk_FUN_100063d0(param_4,0x400);
    (&DAT_10031f5c)[iVar1 * 0x8d] = puVar2;
  }
  else {
    (&DAT_10031f58)[iVar1 * 0x8d] = 0;
    (&DAT_10031f5c)[iVar1 * 0x8d] = 0;
  }
  thunk_FUN_10006b70(param_3,param_4,&DAT_10031d30 + iVar1 * 0x8d);
  return iVar1;
}

