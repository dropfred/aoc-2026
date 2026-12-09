#[derive(Clone, Copy, Debug)]
pub struct Grid {
    pub width: usize,
    pub height: usize,
}

impl Grid {
    pub fn from_slice(slice: &[u8]) -> Self {
        let newline_position = slice.iter().position(|b| *b == b'\n').unwrap();
        Self { width: newline_position, height: slice.len() / (newline_position + 1) }
    }

    pub fn get_index(&self, x: usize, y: usize) -> usize {
        ((self.width + 1) * y) + x
    }

    pub fn get_grid_position(&self, index: usize) -> (usize, usize) {
        (index % (self.width + 1), index / (self.width + 1))
    }

    pub fn get_square_length_limit(&self, x: usize, y: usize) -> usize {
        self.width.saturating_sub(x).min(self.height.saturating_sub(y))
    }

}

pub fn part1(input: &[u8]) -> usize {

    let grid = Grid::from_slice(input);

    input.iter()
        .enumerate()
        .filter_map(|(idx, b)| if *b == b'#' { Some(idx) } else { None })
        .map(|idx| {
            let (x, y) = grid.get_grid_position(idx);
        
            (1..grid.get_square_length_limit(x, y))
                .filter(|square_size| {
                    let tr = grid.get_index(x + square_size, y);
                    let bl = grid.get_index(x, y + square_size);
                    let br = grid.get_index(x + square_size, y + square_size);
                    input[tr] == b'#' && input[bl] == b'#' && input[br] == b'#'
                }).count()
        }).sum()
    
}

pub fn part2(input: &[u8]) -> usize {

    let grid = Grid::from_slice(input);

    input.iter()
        .enumerate()
        .filter_map(|(idx, b)| if *b == b'#' { Some(grid.get_grid_position(idx)) } else { None })
        .map(|(x, y)| {
            let max_u = grid.width - x;
            let max_v = std::cmp::min(x + 1, grid.height - y);

            (0..max_v)
                .flat_map(|v| {
                    (1..max_u.min(grid.height - v - y)).map(move |u| (u,v))
                })
                .filter(|(u, v)| {
                    let tr = grid.get_index(x + u, y + v);
                    let bl = grid.get_index(x - v, y + u);
                    let br = grid.get_index(x + u - v, y + u + v);
                    input[tr] == b'#' && input[bl] == b'#' && input[br] == b'#'
                }).count()
        }).sum()
}
