/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100064e0 FUN_100064e0
 * Signature and identifiers may be inferred. Body: 100064e0-100065a3
 * Decompiler message: 
 */

int __cdecl
FUN_100064e0(int param_1,int param_2,undefined4 *param_3,undefined4 *param_4,undefined4 param_5,
            int param_6)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = thunk_FUN_100060b0(param_1,param_2,param_3,0);
  (&DAT_10031d50)[iVar1 * 0x8d] = param_6;
  (&DAT_10031d48)[iVar1 * 0x8d] = param_1;
  (&DAT_10031d4c)[iVar1 * 0x8d] = param_2;
  *(undefined4 *)(&DAT_10031d40 + iVar1 * 0x234) = param_5;
  (&DAT_10031f60)[iVar1 * 0x8d] = 0;
  if (param_6 == 0) {
    puVar2 = thunk_FUN_10006440(param_3,((-(uint)(param_4 != (undefined4 *)0x0) & 0xfffffffd) + 4) *
                                        param_1 * param_2);
    (&DAT_10031f58)[iVar1 * 0x8d] = puVar2;
    puVar2 = thunk_FUN_10006440(param_4,0x400);
    (&DAT_10031f5c)[iVar1 * 0x8d] = puVar2;
  }
  else {
    (&DAT_10031f58)[iVar1 * 0x8d] = 0;
    (&DAT_10031f5c)[iVar1 * 0x8d] = 0;
  }
  thunk_FUN_10006be0(param_3,param_4,&DAT_10031d30 + iVar1 * 0x8d);
  return iVar1;
}

