# roc build day01.roc

# import "data/day_01/test.txt" as data : Str

# main! = |_| {
# 	# echo!("Hello, World!\n")
# 	# echo!(data)

# 	# data.trim().split_on("\n")
# 	# uniq = Set.from_list(data.trim().split_on("\n").map(|s| s.trim()))

# 	# List.for_each!(Set.from_list(data.trim().split_on("\n").map(|s| s.trim())).to_list(), |s| echo!(s.concat("\n")))

# 	uniq = Dict.empty()
# 	List.for_each!(
# 		data.trim().split_on("\n").map(|s| s.trim()),
# 		|s|
# 			if !uniq.contains(s) {
# 				dict = uniq.insert(s, 0)
# 			},
# 	)

# 	Ok({})
# }

app [main] {
    pf: platform "https://github.com/roc-lang/basic-cli/releases/download/0.18.0/IKJ4n8kJ6f7Qk6pWvX..."
}

import pf.Stdout
import pf.Stdin
import Dict
import Str
import List

solve : Str -> I64
solve = |input|
    ids =
        input
        |> Str.split_on("\n")
        |> List.keep_map(|line|
            line
            |> Str.to_i64()
            |> Result.to_option
        )

    frequencies =
        ids
        |> List.walk(Dict.empty(), |dict, id|
            Dict.update(dict, id, |count|
                when count is
                    Some(n) -> Some(n + 1)
                    None -> Some(1)
            )
        )

    top_three =
        frequencies
        |> Dict.to_list()
        |> List.sort_with(|a, b|
            if a.2 > b.2 then
                GT
            else if a.2 < b.2 then
                LT
            else
                EQ
        )
        |> List.take_last(3)

    top_three
    |> List.map(|(id, _count)| id)
    |> List.walk(1, |product, id| product * id)


main =
    input = Stdin.line!()

    answer = solve(input)

    Stdout.line!("Part 1: $(Num.to_str(answer))")