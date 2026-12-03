import "input.txt" as commands : List(U8)
colors = ['r', 'o', 'y', 'g', 'b', 'v']

get_steps = |curr, target| {
    next = match curr {
        # roygbv
        'r' => 'o'
        'o' => 'y'
        'y' => 'g'
        'g' => 'b'
        'b' => 'v'
        'v' => 'r'
        _ => crash "get_steps: invalid color"
    }

    if next != target {
        return 1 + get_steps(next, target)
    }

    1
}

main! = |_| {
    var $count = 0
    var $curr = 'r'

    for c in List.keep_if(commands, |ch| List.contains(colors, ch)) {
        $count = $count + get_steps($curr, c)
        $curr = c
    }

    echo!("Puzzle 1: ${$count.to_str()}\n")

    puzzle2 = List.len(List.keep_if(commands, |ch| List.contains(colors, ch))) * 6 - 5
    echo!("Puzzle 2: ${puzzle2.to_str()}\n")

    Ok({})
}
