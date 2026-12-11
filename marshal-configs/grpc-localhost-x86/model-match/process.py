import pandas as pd

def process_csv(file_path):
    df = pd.read_csv(file_path, header=None, names=['GivenAcc', 'AccID', 'SchedRuntimeNs', 'OpRuntime', 'BlockTime'])
    avg = sum(df['SchedRuntimeNs']) / len(df['SchedRuntimeNs'])
    p50 = df['SchedRuntimeNs'].quantile(0.5)
    p90 = df['SchedRuntimeNs'].quantile(0.9)
    p99 = df['SchedRuntimeNs'].quantile(0.99)
    pct_given = sum(df['GivenAcc']) / len(df['GivenAcc'])
    return avg, p50, p90, p99, pct_given

def process_file(filename, override_decomp=False):
    with open(filename, 'r') as f:
        prog_idx = ""
        msg_idx = 0
        var_idx = 0
        msg_type = ""
        total_iters = 0
        ser_l = 0
        comp_l= 0
        enc_l = 0
        ser_data = []
        comp_data = []
        enc_data = []
        dec_data = []
        decomp_data= []
        deser_data = []

        rows = []

        i = 0
        for l in f:
            if i == 0:
                data = l.split(',')
                prog_idx = data[0]
                msg_idx = int(data[1])
                var_idx = int(data[2])
                msg_type = data[3]
                total_iters = int(data[4])
                ser_l = int(data[5])
                comp_l = int(data[6])
                enc_l = int(data[7]) # might differ by 16B
            else:
                data = l[:-2].split(',')
                converted_data = []
                for d in data:
                    converted_data.append(int(d))
                if i == 1:
                    ser_data = converted_data
                elif i == 2:
                    comp_data = converted_data
                elif i == 3:
                    enc_data = converted_data
                elif i == 4:
                    dec_data = converted_data
                elif i == 5:
                    decomp_data = converted_data
                elif i == 6:
                    deser_data = converted_data
                assert(len(converted_data) == total_iters)

            i += 1

            if i == 7:
                all_runtimes = zip(ser_data, comp_data, enc_data, dec_data, decomp_data, deser_data)
                for j, (ser, comp, enc, dec, decomp, deser) in enumerate(all_runtimes):
                    rows.append({
                        'MsgType': msg_type,
                        'ProgIdx': prog_idx,
                        'MsgIdx': msg_idx,
                        'VarIdx': var_idx,
                        'Iter': j,
                        'SerLen': ser_l,
                        'CompLen': comp_l,
                        'EncLen': enc_l,
                        'SerRuntime': ser,
                        'CompRuntime': comp,
                        'EncRuntime': enc,
                        'DecRuntime': dec,
                        'DecompRuntime': decomp,
                        'DeserRuntime': deser,
                    })

            i = i % 7

        df = pd.DataFrame(rows)
        df = df.sort_values(by=["MsgType", "ProgIdx", "MsgIdx", "VarIdx"])

        # ensure no runtime is 0 (replace it with the min within that column)
        mins = []
        for col in ["SerRuntime", "CompRuntime", "EncRuntime", "DecRuntime", "DecompRuntime", "DeserRuntime"]:
            mins.append(df[col][df[col] > 0].min())
        for col in ["SerRuntime", "CompRuntime", "EncRuntime", "DecRuntime", "DecompRuntime", "DeserRuntime"]:
            df[col] = df[col].replace(0, min(mins))

        df['SerThroughputGbps'] = 8*df['SerLen'] / df['SerRuntime']
        df['CompThroughputGbps'] = 8*df['SerLen'] / df['CompRuntime']
        df['EncThroughputGbps'] = 8*df['CompLen'] / df['EncRuntime']
        df['DecThroughputGbps'] = 8*df['EncLen'] / df['DecRuntime']
        df['DecompThroughputGbps'] = 8*df['CompLen'] / df['DecompRuntime']
        df['DeserThroughputGbps'] = 8*df['SerLen'] / df['DeserRuntime']

        if override_decomp:
            # TODO: HACK since the accelerated decomp measurement is broken on accs
            # snapppy decomp: 11.449064957741879 GB/s accelerated vs. 1.1200188718963422 GB/s Xeon
            # snappy comp: 5.8411927630834475 GB/s accel. vs. 0.3619137052559784 GB/s Xeon
            # so on the accelerator it is ~2x faster than comp
            df["DecompThroughputGbps"] = df["CompThroughputGbps"] * 1.96
            print("Overriding 'DecompThroughputGbps'")

        # df['SerCompThroughputRatio'] = df['SerThroughputGbps'] / df['CompThroughputGbps']
        # df['CompEncThroughputRatio'] = df['CompThroughputGbps'] / df['EncThroughputGbps']
        # df['DecDecompThroughputRatio'] = df['DecThroughputGbps'] / df['DecompThroughputGbps']
        # df['DecompDeserThroughputRatio'] = df['DecompThroughputGbps'] / df['DeserThroughputGbps']
        return df
