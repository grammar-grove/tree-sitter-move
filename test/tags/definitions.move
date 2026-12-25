module a::m {
    //    ^ definition.module
    const LIMIT: u64 = 1;
    //    ^ definition.constant
    public struct S has drop {}
    //            ^ definition.class
    public enum E { A }
    //          ^ definition.class
    native fun n();
    //         ^ definition.function
    macro fun m() {}
    //        ^ definition.macro
    fun f() {
    //  ^ definition.function
        n();
    //  ^ reference.call
    }
}

module a::imports {
    //    ^ definition.module
    use std::vector;
    //       ^ reference.module
    use std::option::Option;
    //       ^ reference.module
    friend a::peer;
    //        ^ reference.module
}

address b {
    module legacy {}
    //     ^ definition.module
}
