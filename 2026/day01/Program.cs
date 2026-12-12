var input = await GetInput("input.txt");

var orderedItems = input.GroupBy(id => id)
                        .OrderByDescending(s => s.Count())
                        .Select(s => s.First())
                        .ToList();

var topItems = orderedItems.Take(3);
var part1Result = Calculate(topItems);

var lastItems = orderedItems.TakeLast(3);
var part2Result = Calculate(lastItems);

Console.WriteLine($"Part1: {part1Result}");
Console.WriteLine($"Part2: {part2Result}");
return;

int Calculate(IEnumerable<int> numbers) => numbers.Aggregate(1, (current, num) => current * num);

async Task<IEnumerable<int>> GetInput(string file, CancellationToken token = default)
{
    var lines = await File.ReadAllLinesAsync(file, token);
    
    return lines.Select(int.Parse);
}