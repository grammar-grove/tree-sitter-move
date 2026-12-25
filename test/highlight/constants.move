module a::b {
    const MAX_SIZE: u64 = 1;

    fun f(): u64 {
        MAX_SIZE
    //  ^ constant.name
    }
}

address std {
// <- keyword
//      ^ namespace.module.address
    module m {}
}
