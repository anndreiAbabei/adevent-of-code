#!/usr/bin/env dotnet

var input = (await GetInput("input.txt")).ToArray();
var orderedInput = input;

var part1Result = CalculateDistance(input);
var part2Result = CalculateDistance(orderedInput);

Console.WriteLine($"Part1: {part1Result}");
Console.WriteLine($"Part2: {part2Result}");

return;

static int CalculateDistance(char[] input)
{
    var waypoints = GetWaypoints();
    var curDist = -1;
    var i = 0;
    var index = 0;

    foreach (var waypoint in waypoints)
    {
        if(index > input.Length - 1)
            break;
    
        var cur = input[index];
        curDist++;

        if (cur != waypoint)
            continue;
        
        index++;
        i += curDist;
        curDist = 0;
    }
    return i;
}

async Task<IEnumerable<char>> GetInput(string file, CancellationToken token = default) => await File.ReadAllTextAsync(file, token);

static IEnumerable<char> GetWaypoints()
{
    var idx = 0;
    var items = "roygbv".ToCharArray();

    while (true)
        yield return items[idx++ % items.Length];
}